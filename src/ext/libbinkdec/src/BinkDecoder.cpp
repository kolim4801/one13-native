/*
 * libbinkdec - Bink video decoder
 * Copyright (C) 2011 Barry Duncan
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301  USA
 */

/* This code is based on the Bink decoder from the FFmpeg project which can be obtained from http://www.ffmpeg.org/
 * below is the license from FFmpeg
 * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * */

/*
 * Bink video decoder
 * Copyright (c) 2009 Konstantin Shishkov
 * Copyright (C) 2011 Peter Ross <pross@xvid.org>
 *
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#include "BinkDecoder.h"
#include "LogError.h"
#include "FFmpeg_includes.h"
#include "bd_mem.h"

#include <cstring>

namespace {
constexpr uint32_t kMaxAudioPacketSize = 16 * 1024 * 1024;
}

BinkDecoder::BinkDecoder()
{
	nFrames = 0;
	currentFrame = 0;
	for (int i = 0; i < BINK_NB_SRC; i++)
	{
		bundle[i].data = NULL;
	}
}

BinkDecoder::~BinkDecoder()
{
	for (uint32_t i = 0; i < planes.size(); i++)
	{
		bd_free( planes[i].current );
		bd_free( planes[i].last );
	}

	FreeBundles();

	for (uint32_t i = 0; i < audioTracks.size(); i++)
	{
		bd_free( audioTracks[i]->buffer );
		bd_free( audioTracks[i]->blockBuffer );

		if (kTransformTypeRDFT == audioTracks[i]->transformType)
			ff_rdft_end(&audioTracks[i]->trans.rdft);
		else if (kTransformTypeDCT == audioTracks[i]->transformType)
			ff_dct_end(&audioTracks[i]->trans.dct);

		audioTracks[i]->~AudioTrack();
		bd_free( audioTracks[i] );
	}
}

uint32_t BinkDecoder::GetNumFrames() const
{
	return nFrames;
}

uint32_t BinkDecoder::GetCurrentFrameNum() const
{
	return currentFrame;
}

float BinkDecoder::GetFrameRate() const
{
	return (float)fpsDividend / (float)fpsDivider;
}

float BinkDecoder::GetFrameTime() const
{
	return (float)fpsDivider / (float)fpsDividend;
}

void BinkDecoder::GotoFrame(uint32_t frameNum)
{
	// seek to the desired frame (just set currentFrame)
	currentFrame = frameNum;

	// what else? (memset some stuff?)
}

bool BinkDecoder::Open(bdec_file_io_t io, void *usrData)
{
	// open the file (read only)
	file.Open(io, usrData);

	// check the file signature
	signature = file.ReadUint32BE();
	if ((signature != kBIKfID)
		&& (signature != kBIKgID)
		&& (signature != kBIKhID)
		&& (signature != kBIKiID))
	{
		BinkCommon::LogError("Unknown Bink signature");
		return false;
	}

	const uint32_t storedFileSize = file.ReadUint32LE();
	if (storedFileSize > INT32_MAX - 8)
		return false;
	fileSize = storedFileSize + 8;

	nFrames = file.ReadUint32LE();

	if (!nFrames || nFrames > 1000000)
	{
		BinkCommon::LogError("Invalid Bink frame count");
		return false;
	}

	largestFrameSize = file.ReadUint32LE();
	if (largestFrameSize > fileSize)
	{
		BinkCommon::LogError("Largest frame size is greater than file size");
		return false;
	}

	// skip some unknown data
	file.Skip(4);

	frameWidth  = file.ReadUint32LE();
	frameHeight = file.ReadUint32LE();
	fpsDividend = file.ReadUint32LE();
	fpsDivider  = file.ReadUint32LE();
	videoFlags  = file.ReadUint32LE();

	nAudioTracks = file.ReadUint32LE();
	if (!frameWidth || frameWidth > 4096 || !frameHeight || frameHeight > 4096
		|| !fpsDividend || !fpsDivider || nAudioTracks > 16)
	{
		BinkCommon::LogError("Invalid Bink dimensions, frame rate or audio track count");
		return false;
	}

	const uint32_t headerSize = 44 + 12 * nAudioTracks + 4 * nFrames;
	if (headerSize > fileSize || file.HasError())
		return false;

	// audio is available
	if (nAudioTracks)
	{
		// skip some useless values (unknown and audio channels)
		if (!file.Skip(4 * nAudioTracks))
			return false;

		for (uint32_t i = 0; i < nAudioTracks; i++)
		{
			uint16_t sampleRate = file.ReadUint16LE();
			uint16_t flags      = file.ReadUint16LE();

			if (file.HasError() || !CreateAudioTrack(sampleRate, flags))
				return false;
		}

		// skip the audio track IDs
		if (!file.Skip(4 * nAudioTracks))
			return false;
	}

	// read the video frames
	frames.resize(nFrames);

	uint32_t pos, nextPos;

	nextPos = file.ReadUint32LE();

	for (uint32_t i = 0; i < nFrames; i++)
	{
		pos = nextPos;
		if (i == nFrames - 1)
		{
			nextPos = fileSize;
			frames[i].keyFrame = 0;
		}
		else
		{
			nextPos = file.ReadUint32LE();
			frames[i].keyFrame = pos & 1;
		}

		pos &= ~1u;
		if (i != nFrames - 1)
			nextPos &= ~1u;

		if (pos < headerSize || nextPos < pos || nextPos > fileSize || file.HasError())
		{
			BinkCommon::LogError("Invalid Bink frame offsets");
			return false;
		}

		frames[i].offset = pos;
		frames[i].size   = nextPos - pos;
	}

	// determine buffer sizes for audio tracks
	if (!file.Seek(fileSize - 1))
		return false;
	file.ReadByte();
	if (!file.Seek(frames[0].offset))
		return false;
	uint32_t frameSize = frames[0].size;

	for (uint32_t trackIndex = 0; trackIndex < audioTracks.size(); trackIndex++)
	{
		// check for audio
		if (frameSize < 4)
			return false;
		uint32_t audioPacketSize = file.ReadUint32LE();
		if (file.HasError() || audioPacketSize > kMaxAudioPacketSize || audioPacketSize > frameSize - 4)
			return false;
		frameSize -= 4 + audioPacketSize;

		if (audioPacketSize >= 4)
		{
			// size in bytes of largest decoded audio
			uint32_t reportedSize = file.ReadUint32LE();
			if (file.HasError() || reportedSize > kMaxAudioPacketSize)
				return false;

			AudioTrack *track = audioTracks[trackIndex];

			// size in bytes
			track->bufferSize = reportedSize;
			if (reportedSize)
			{
				track->buffer = static_cast<uint8_t*>( bd_malloc( reportedSize ) );
				if (!track->buffer)
					return false;
			}

			audioPacketSize -= 4;
		}
		if (!file.Skip(audioPacketSize))
			return false;
	}

	hasAlpha = videoFlags & kFlagAlpha;
	swapPlanes = signature >= kBIKhID;

	InitBundles();
	InitTrees();

	planes.resize(hasAlpha ? 4 : 3);
	const uint32_t chromaWidth = (frameWidth + 1) / 2;
	const uint32_t chromaHeight = (frameHeight + 1) / 2;
	return planes[0].Init(frameWidth, frameHeight)
		&& planes[1].Init(chromaWidth, chromaHeight)
		&& planes[2].Init(chromaWidth, chromaHeight)
		&& (!hasAlpha || planes[3].Init(frameWidth, frameHeight));
}

void BinkDecoder::GetNextFrame(YUVbuffer yuv)
{
	for (auto *track : audioTracks)
		track->bytesReadThisFrame = 0;

	if (currentFrame >= nFrames || currentFrame >= frames.size()
		|| !file.Seek(frames[currentFrame].offset))
		return;

	uint32_t packetOffset = frames[currentFrame].offset;
	uint32_t frameSize = frames[currentFrame].size;

	for (uint32_t trackIndex = 0; trackIndex < audioTracks.size(); trackIndex++)
	{
		// check for audio
		if (frameSize < 4)
			return;
		uint32_t audioPacketSize = file.ReadUint32LE();
		if (file.HasError() || audioPacketSize > kMaxAudioPacketSize || audioPacketSize > frameSize - 4)
			return;

		frameSize -= 4 + audioPacketSize;
		packetOffset += 4 + audioPacketSize;

		if (audioPacketSize >= 4)
		{
			uint32_t reportedSize = file.ReadUint32LE();
			if (file.HasError() || reportedSize > kMaxAudioPacketSize)
				return;
			if (audioPacketSize > 4 && audioTracks[trackIndex]->bufferSize)
				AudioPacket(trackIndex, audioPacketSize - 4);
		}
		if (!file.Seek(packetOffset))
			return;
	}

	// get video packet
	if (!frameSize || frameSize > UINT32_MAX / 8)
		return;
	VideoPacket(frameSize);

	// set planes data
	for (uint32_t i = 0; i < planes.size(); i++)
	{
		yuv[i].width  = planes[i].width;
		yuv[i].height = planes[i].height;
		yuv[i].pitch  = planes[i].pitch;
		yuv[i].data   = planes[i].last;
	}

	// frame done
	currentFrame++;
}

bool Plane::Init( uint32_t w, uint32_t h )
{
	// align to 16 bytes
	w += ( 0x10 - ( w & 0xF ) ) & 0xF;
	h += ( 0x10 - ( h & 0xF ) ) & 0xF;

	const size_t size = static_cast<size_t>(w) * h;
	current = static_cast<uint8_t*>( bd_malloc( size ) );
	last = static_cast<uint8_t*>( bd_malloc( size ) );
	if (current)
		std::memset(current, 0, size);
	if (last)
		std::memset(last, 0, size);
	this->width = w;
	this->height = h;
	this->pitch = w;

	return current && last;
}
