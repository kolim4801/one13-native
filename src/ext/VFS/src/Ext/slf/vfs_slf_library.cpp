/* Modified 2026-12-14 by the JA2 Native Port contributors: SLF dir entries are read with their
 * on-disk size (v1: 276 bytes, v2.0/iVersion>=0x200: 280 bytes with trailing CRC32) — the unpacked
 * structs padded out to 280/284 and desynced v1 tables, and the first v2 fix (a1cd95e) read
 * sizeof(DIRENTRY_V2)=284 instead of 280. Read the unversioned French GOG map directory and ignore its overwritten A1 entry. Also remap explicit MOUNT_POINT="Maps" on Campaigns/<campaign> MAPS.SLF archives into Maps/ without nesting.
 *
 * bfVFS : vfs/Ext/slf/vfs_slf_library.cpp
 *  - implements Library interface, creates library object from SLF archive files
 *
 * Copyright (C) 2008 - 2010 (BF) john.bf.smith@googlemail.com
 * 
 * This file is part of the bfVFS library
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

#ifdef VFS_WITH_SLF

#include <vfs/Ext/slf/vfs_slf_library.h>
#include <vfs/Core/Location/vfs_lib_dir.h>
#include <vfs/vfs_config.h>
#include <vfs/Core/Interface/vfs_directory_interface.h>
#include <vfs/Core/File/vfs_lib_file.h>
#include <vfs/Core/vfs_file_raii.h>

#include <algorithm>
#include <cstring>
#include <vector>

namespace slf
{
	typedef vfs::UInt32 DWORD;
	// copy from WinDef.h
	typedef struct _FILETIME {
		DWORD dwLowDateTime;
		DWORD dwHighDateTime;
	} FILETIME, *PFILETIME, *LPFILETIME;

	typedef void* HANDLE;

	const vfs::UInt32 FILENAME_SIZE		= 256;
	const vfs::UInt32 PATH_SIZE			= 80;

	const vfs::UInt32 FILE_OK			= 0;
	const vfs::UInt32 FILE_DELETED		= 0xff;
	const vfs::UInt32 FILE_OLD			= 1;
	const vfs::UInt32 FILE_DOESNT_EXIST	= 0xfe;

	struct  LIBHEADER
	{
		vfs::Byte		sLibName[ FILENAME_SIZE ];
		vfs::Byte		sPathToLibrary[ FILENAME_SIZE ];
		vfs::Int32		iEntries;
		vfs::Int32		iUsed;
		vfs::UInt16		iSort;
		vfs::UInt16		iVersion;
		vfs::UByte		fContainsSubDirectories;
		vfs::Int32		iReserved;
	};

	// H-14-Vis-F1: the on-disk dir entry is byte-packed — with natural alignment FILETIME
	// (align 4) pads ubReserved out and sizeof(DIRENTRY) becomes 280 (v2 size!) while a v2
	// subclass adds its CRC *behind* that tail padding at 284. Both desync the dir table.
#pragma pack(push, 1)
	struct  DIRENTRY
	{
		vfs::Byte		sFileName[ FILENAME_SIZE ];
		vfs::UInt32		uiOffset;
		vfs::UInt32		uiLength;
		vfs::UInt8		ubState;
		vfs::UInt8		ubReserved;
		FILETIME		sFileTime;
		vfs::UInt16		usReserved2;
	};
	// SLF v2.0 archives (iVersion >= 0x200, e.g. all GOG Classic packs) append a UINT32 CRC32
	// to every dir entry: 280 instead of 276 bytes per entry.
	struct  DIRENTRY_V2 : public DIRENTRY
	{
		vfs::UInt32		uiCRC32;
	};
#pragma pack(pop)
	// entry size of an archive's dir table (v1: 276, v2.0: 280)
	inline vfs::Int32 slfEntrySize( vfs::UInt16 version )
	{
		return version >= 0x200 ? sizeof(DIRENTRY_V2) : sizeof(DIRENTRY);
	}
}; // end namespace slf

// H-14-Vis-F1: lock the strides to the on-disk layout (256+4+4+1+1+8+2 [+4 CRC])
static_assert(sizeof(slf::DIRENTRY)    == 276, "SLF v1 dir entry must be the packed 276-byte on-disk layout");
static_assert(sizeof(slf::DIRENTRY_V2) == 280, "SLF v2.0 dir entry must be the packed 280-byte on-disk layout");

/********************************************************************************************/
/********************************************************************************************/
/********************************************************************************************/

vfs::CSLFLibrary::CSLFLibrary(tReadableFile *pLibraryFile, vfs::Path const& sMountPoint, bool bOwnFile)
: vfs::CUncompressedLibraryBase(pLibraryFile,sMountPoint,bOwnFile)
{};

vfs::CSLFLibrary::~CSLFLibrary() 
{
}

bool vfs::CSLFLibrary::init()
{
	if(!m_libraryFile)
	{
		return false;
	}
	try
	{
		closeLibrary();
		vfs::COpenReadFile rfile(m_libraryFile);

		slf::LIBHEADER LibFileHeader;
		vfs::size_t bytesRead = m_libraryFile->read((vfs::Byte*)&LibFileHeader, sizeof( slf::LIBHEADER ));
		VFS_THROW_IFF(bytesRead == sizeof( slf::LIBHEADER ), L"");

		vfs::Path oLibPath;
		//if the library has a path
		if( strlen( (char*)LibFileHeader.sPathToLibrary ) != 0 )
		{
			oLibPath = vfs::Path( LibFileHeader.sPathToLibrary );
		}
		else
		{
			//else the library name does not contain a path ( most likely either an error or it is the default path )
			oLibPath = vfs::Path( vfs::Const::EMPTY() );
		}
		if(m_mountPoint.empty())
		{
			m_mountPoint = oLibPath;
		}
		else
		{
			// UB campaign MAPS.SLF archives store "Campaigns\\<Campaign>\\" as sPathToLibrary;
			// when mounted explicitly at "Maps", remap entries directly into Maps/ instead of
			// nesting under "Maps\\Campaigns\\..." (or "Maps\\Maps\\").
			vfs::Path libHead, libTail;
			oLibPath.splitFirst(libHead, libTail);
			const vfs::Path mapsPath(L"Maps");
			if(!(m_mountPoint == mapsPath && (libHead == vfs::Path(L"Campaigns") || oLibPath == mapsPath)))
			{
				m_mountPoint += oLibPath;
			}
		}

		// French GOG Maps.slf declares version zero but uses the 280-byte directory.
		const bool unversionedMaps = LibFileHeader.iVersion == 0 && LibFileHeader.iSort == 0 &&
			LibFileHeader.sLibName[0] == 0 && std::memcmp(LibFileHeader.sPathToLibrary, "maps\\", 6) == 0;
		const vfs::size_t entrySize = unversionedMaps ? sizeof(slf::DIRENTRY_V2) : slf::slfEntrySize(LibFileHeader.iVersion);
		const vfs::size_t fileSize = m_libraryFile->getSize();
		VFS_THROW_IFF(fileSize >= sizeof(LibFileHeader) && LibFileHeader.iEntries >= 0 &&
			static_cast<vfs::size_t>(LibFileHeader.iEntries) <= (fileSize - sizeof(LibFileHeader)) / entrySize,
			L"Invalid SLF directory size");
		const vfs::size_t tableBytes = static_cast<vfs::size_t>(LibFileHeader.iEntries) * entrySize;
		m_libraryFile->setReadPosition(fileSize - tableBytes);
		const vfs::size_t chunkEntries = 256;
		std::vector<vfs::Byte> table(std::min(static_cast<vfs::size_t>(LibFileHeader.iEntries), chunkEntries) * entrySize);

		//loop through the library and determine the number of files that are FILE_OK
		//ie.  so we dont load the old or deleted files
		slf::DIRENTRY_V2 DirEntryBuf; // v2 layout is a superset; entry size picked by archive version (H-14-Vis-F1)
		slf::DIRENTRY const& DirEntry = DirEntryBuf;
		vfs::Path oDir, oFile;
		vfs::Path oDirPath, lastDir;
		vfs::TDirectory<ILibrary::tWriteType>* lastDirObj = NULL;
		for(vfs::UInt32 uiLoop=0; uiLoop < (vfs::UInt32)LibFileHeader.iEntries; uiLoop++ )
		{
			const vfs::size_t chunkOffset = static_cast<vfs::size_t>(uiLoop) % chunkEntries;
			if(chunkOffset == 0)
			{
				const vfs::size_t remaining = static_cast<vfs::size_t>(LibFileHeader.iEntries) - uiLoop;
				const vfs::size_t chunkBytes = std::min(remaining, chunkEntries) * entrySize;
				bytesRead = m_libraryFile->read(&table[0], chunkBytes);
				VFS_THROW_IFF(bytesRead == chunkBytes, L"");
			}
			std::memset(&DirEntryBuf, 0, sizeof(DirEntryBuf));
			std::memcpy(&DirEntryBuf, &table[chunkOffset * entrySize], entrySize);

			if( DirEntry.ubState == slf::FILE_OK )
			{
				// The archive header overwrites the first bytes of A1.DAT.
				if (unversionedMaps && uiLoop == 0 && DirEntry.uiOffset == 0 &&
					std::memcmp(DirEntry.sFileName, "A1.DAT", 7) == 0) continue;
				vfs::Path sPath(vfs::String::as_utf16(DirEntry.sFileName));
				sPath.splitLast(oDir,oFile);
				oDirPath = m_mountPoint;
				if(!oDir.empty())
				{
					oDirPath += oDir;
				}

				// get or create according directory object
				vfs::TDirectory<ILibrary::tWriteType>* pLD = NULL;
				if(lastDirObj && lastDir == oDirPath)
					pLD = lastDirObj;
				else
				{
					tDirCatalogue::iterator it = m_dirs.find(oDirPath);
					if(it != m_dirs.end()) pLD = it->second;
					else
					{
						pLD = new vfs::CLibDirectory(oDirPath,oDirPath);
						m_dirs.insert(std::make_pair(oDirPath,pLD));
					}
					lastDir = oDirPath;
					lastDirObj = pLD;
				}
				// create file
				vfs::CLibFile *pFile = vfs::CLibFile::create(oFile,pLD,this);
				// add file to directory
				VFS_THROW_IFF(pLD->addFile(pFile), L"");

				// link file data struct to file object
				m_fileData.insert(std::make_pair(pFile, SFileData(DirEntry.uiLength, DirEntry.uiOffset)));
			} // end if
		} // end for
		return true;
	}
	catch(std::exception& ex)
	{
		VFS_LOG_ERROR(ex.what());
		return false;
	}
}

#endif // VFS_WITH_SLF
