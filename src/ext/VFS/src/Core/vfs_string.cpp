// Modified 2026-12-16 by the JA2 Native Port contributors: Guard locale conversions, bound wide-to-narrow input, and case-fold unsigned bytes.
// Modified 2026-12-02: Fold wide strings without locale dependence and preserve malformed UTF-8 path bytes.
/* 
 * bfVFS : vfs/Core/vfs_string.cpp
 *  - string class that allows conversions to/from Unicode representation (uses wchar_t internally)
 *  - comparison, concatenation, stream output class/functions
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

#include <vfs/Core/vfs_string.h>
#include <utf8.h>

#include <cctype>
#include <climits>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <limits>

#include <vfs/Core/vfs_debug.h>
////////////////////////////////////////////////////////////////////

namespace _StrCmp
{
	static inline wchar_t Fold(wchar_t c)
	{
		if ((c >= L'a' && c <= L'z') ||
		    (c >= L'\u00e0' && c <= L'\u00f6') ||
		    (c >= L'\u00f8' && c <= L'\u00fe'))
			return c - (L'a' - L'A');

		switch (c)
		{
			case L'\u0161': return L'\u0160';
			case L'\u0153': return L'\u0152';
			case L'\u017e': return L'\u017d';
			case L'\u00ff': return L'\u0178';
			default: return c;
		}
	}

	////////////////////////////////////////////////////////////////
	static inline void Advance( const char*& s1, const char*& s2 )
	{
		while (*s1 && *s2 && std::toupper(static_cast<unsigned char>(*s1)) == std::toupper(static_cast<unsigned char>(*s2)))
		{
			++s1;
			++s2;
		}
	}
	static inline void Advance( const wchar_t*& s1, const wchar_t*& s2 )
	{
		while (*s1 && *s2 && Fold(*s1) == Fold(*s2))
		{
			++s1;
			++s2;
		}	
	}
	template<typename CharType>
	static inline void AdvanceCase( const CharType*& s1, const CharType*& s2 )
	{
		while (*s1 && *s2 && (*s1 == *s2))
		{
			++s1;
			++s2;
		}	
	}
	////////////////////////////////////////////////////////////////
	template<typename CharType>
	static inline bool Equal( const CharType* s1, const CharType* s2 )
	{
		return !(*s1 || *s2);
	}
	////////////////////////////////////////////////////////////////
	static inline bool Less( const wchar_t* s1, const wchar_t* s2 )
	{
		if (!*s1) return *s2 != 0;
		if (!*s2) return false;
		return Fold(*s1) < Fold(*s2);
	}
	static inline bool Less( const char* s1, const char* s2 )
	{
		if (!*s1) return *s2 != 0;
		if (!*s2) return false;
		return std::toupper(static_cast<unsigned char>(*s1)) < std::toupper(static_cast<unsigned char>(*s2));
	}
	template<typename CharType>
	static inline bool LessCase( const CharType* s1, const CharType* s2 )
	{
		if (!*s1) return *s2 != 0;
		if (!*s2) return false;
		return (*s1) < (*s2);
	}
}

////////////////////////////////////////////////////////////////////

bool vfs::String::lessCase(const vfs::String::char_t* s1, const vfs::String::char_t* s2)
{
	_StrCmp::AdvanceCase(s1,s2);
	return _StrCmp::LessCase(s1,s2);

}

bool vfs::String::less(const vfs::String::char_t* s1, const vfs::String::char_t* s2)
{
	_StrCmp::Advance(s1,s2);
	return _StrCmp::Less(s1,s2);
}

bool vfs::String::equalCase(const vfs::String::char_t* s1, const vfs::String::char_t* s2)
{
	_StrCmp::AdvanceCase(s1,s2);
	return _StrCmp::Equal(s1,s2);
}

bool vfs::String::equal(const vfs::String::char_t* s1, const vfs::String::char_t* s2)
{
	_StrCmp::Advance(s1,s2);
	return _StrCmp::Equal(s1,s2);
}

////////////////////////////////////////////////////////////////////
///	                    class constructors
////////////////////////////////////////////////////////////////////
vfs::String::String()
{
}
vfs::String::String(const char* str)
{
	vfs::String::as_utf16(str,_str);
}
vfs::String::String(std::string const& str)
{
	vfs::String::as_utf16(str,_str);
}
vfs::String::String(const wchar_t* str)
{
	_str.assign(str);
}
vfs::String::String(std::wstring const& str)
{
	_str.assign(str);
}

////////////////////////////////////////////////////////////////////
///	                  static class methods
////////////////////////////////////////////////////////////////////
vfs::String::str_t vfs::String::as_utf16(std::string const& str)
{
	vfs::String::str_t s;
	vfs::String::as_utf16(str, s);
	return s;
}
static void decodeUtf8(const char* first, const char* last, std::wstring& result)
{
	result.clear();
	result.reserve(last - first);
	while(first != last)
	{
		utf8::uint32_t cp;
		if(utf8::internal::validate_next(first, last, cp) != utf8::internal::UTF8_OK)
		{
			// Reserve lone low surrogates for bytes that could not be decoded.
			cp = 0xDC00 + static_cast<unsigned char>(*first++);
		}
		if(sizeof(wchar_t) == 2 && cp >= 0x10000)
		{
			result.push_back(static_cast<wchar_t>(0xD800 + ((cp - 0x10000) >> 10)));
			cp = 0xDC00 + ((cp - 0x10000) & 0x3FF);
		}
		result.push_back(static_cast<wchar_t>(cp));
	}
}

void vfs::String::as_utf16(std::string const& str, vfs::String::str_t &str16)
{
	decodeUtf8(str.data(), str.data() + str.size(), str16);
}

vfs::String::str_t vfs::String::as_utf16(const char* str)
{
	vfs::String::str_t s;
	vfs::String::as_utf16(str, s);
	return s;
}
void vfs::String::as_utf16(const char* str, vfs::String::str_t &str16)
{
	if(str != NULL)
		decodeUtf8(str, str + strlen(str), str16);
}

std::string vfs::String::as_utf8(vfs::String const& str)
{
	return str.utf8();
}

static std::string encodeUtf8(const wchar_t* str, size_t length)
{
	std::string result;
	result.reserve(length);
	for(size_t i = 0; i < length; ++i)
	{
		utf8::uint32_t cp = str[i];
		if(sizeof(wchar_t) == 2 && utf8::internal::is_lead_surrogate(cp) && i + 1 < length &&
		   utf8::internal::is_trail_surrogate(str[i + 1]))
		{
			cp = 0x10000 + ((cp - 0xD800) << 10) + (str[++i] - 0xDC00);
		}
		else if(cp >= 0xDC80 && cp <= 0xDCFF)
		{
			result.push_back(static_cast<char>(cp - 0xDC00));
			continue;
		}
		else if(cp >= 0xD800 && cp <= 0xDFFF)
			cp = 0xFFFD;
		utf8::append(cp, std::back_inserter(result));
	}
	return result;
}

std::string vfs::String::as_utf8(std::wstring const& str)
{
	return encodeUtf8(str.data(), str.size());
}

// if 'strlength' is 0, length is determined automatically
std::string vfs::String::as_utf8(const wchar_t* str, vfs::String::size_t strlength)
{
	if(str == NULL)
		return std::string();
	return encodeUtf8(str, strlength == 0 ? wcslen(str) : strlength);
}

// convenience method, for the case it should be used in generic code (overloading)
std::string vfs::String::as_utf8(std::string const& str)
{
	return str;
}

vfs::String::size_t vfs::String::narrow(std::wstring const& src, std::string& dst)
{
	vfs::String::size_t len = vfs::String::narrow(src.c_str(),src.length(),NULL,0);
	if(len != static_cast<size_t>(-1) && len > 0)
	{
		dst.resize(len);
		const vfs::String::size_t written = vfs::String::narrow(src.c_str(),src.length(),&dst[0],len);
		if(written != static_cast<size_t>(-1))
		{
			dst.resize(written);
			return written;
		}
	}
	dst.clear();
	return 0;
}
std::string vfs::String::narrow(wchar_t const* str, vfs::String::size_t length)
{
	std::string s;
	vfs::String::size_t len = vfs::String::narrow(str,length,NULL,0);
	if(len != static_cast<size_t>(-1) && len > 0)
	{
		s.resize(len);
		const vfs::String::size_t written = vfs::String::narrow(str,length,&s[0],len);
		if(written != static_cast<size_t>(-1))
		{
			s.resize(written);
		}
		else
		{
			s.clear();
		}
	}
	return s;
}
// Converts up to src_len wide chars (stopping at L'\0'): returns required byte count (excluding NUL) when dst_str is NULL or dst_len is 0; otherwise writes up to dst_len multibyte bytes (always returning to the initial shift state, NUL-terminated whenever written < dst_len; on conversion error with a non-empty destination buffer, sets dst_str[0] = '\0' and returns static_cast<size_t>(-1)).
vfs::String::size_t vfs::String::narrow(wchar_t const* src_str, vfs::String::size_t src_len, char* dst_str, vfs::String::size_t dst_len)
{
	if(src_str && src_len > 0)
	{
#if !defined(_WIN32) && !defined(WIN32)
		std::mbstate_t state = std::mbstate_t();
		char mb_buf[MB_LEN_MAX];
		if(!dst_str || dst_len == 0)
		{
			size_t total = 0;
			for(size_t i = 0; i < src_len && src_str[i] != L'\0'; ++i)
			{
				const size_t n = std::wcrtomb(mb_buf, src_str[i], &state);
				if(n == static_cast<size_t>(-1))
					return static_cast<size_t>(-1);
				if(n > std::numeric_limits<size_t>::max() - total)
					return static_cast<size_t>(-1);
				total += n;
			}
			const size_t flush_n = std::wcrtomb(mb_buf, L'\0', &state);
			if(flush_n == static_cast<size_t>(-1))
				return static_cast<size_t>(-1);
			if(flush_n > 1)
			{
				const size_t shift_bytes = flush_n - 1;
				if(shift_bytes > std::numeric_limits<size_t>::max() - total)
					return static_cast<size_t>(-1);
				total += shift_bytes;
			}
			return total;
		}

		size_t written = 0;
		size_t i = 0;
		for(; i < src_len && src_str[i] != L'\0' && written < dst_len; ++i)
		{
			std::mbstate_t next_state = state;
			const size_t n = std::wcrtomb(mb_buf, src_str[i], &next_state);
			if(n == static_cast<size_t>(-1))
			{
				dst_str[0] = '\0';
				return static_cast<size_t>(-1);
			}
			std::mbstate_t flush_check_state = next_state;
			char flush_buf[MB_LEN_MAX];
			const size_t flush_check = std::wcrtomb(flush_buf, L'\0', &flush_check_state);
			if(flush_check == static_cast<size_t>(-1))
			{
				dst_str[0] = '\0';
				return static_cast<size_t>(-1);
			}
			const size_t next_shift_bytes = (flush_check > 0) ? (flush_check - 1) : 0;
			if(n > dst_len - written || next_shift_bytes > (dst_len - written) - n)
				break;
			std::memcpy(dst_str + written, mb_buf, n);
			written += n;
			state = next_state;
		}
		const size_t flush_n = std::wcrtomb(mb_buf, L'\0', &state);
		if(flush_n == static_cast<size_t>(-1))
		{
			dst_str[0] = '\0';
			return static_cast<size_t>(-1);
		}
		const size_t shift_bytes = (flush_n > 0) ? (flush_n - 1) : 0;
		if(shift_bytes > 0 && shift_bytes <= dst_len - written)
		{
			std::memcpy(dst_str + written, mb_buf, shift_bytes);
			written += shift_bytes;
		}
		if(written < dst_len)
			dst_str[written] = '\0';
		return written;
#else
		const size_t kMaxChunk = 255;
		wchar_t chunk[256];
		std::mbstate_t state = std::mbstate_t();
		if(!dst_str || dst_len == 0)
		{
			size_t total = 0;
			size_t pos = 0;
			while(pos < src_len && src_str[pos] != L'\0')
			{
				size_t n = 0;
				while(n < kMaxChunk && (pos + n) < src_len && src_str[pos + n] != L'\0')
				{
					chunk[n] = src_str[pos + n];
					++n;
				}
				if(n == kMaxChunk && (pos + n) < src_len && src_str[pos + n] != L'\0' &&
				   static_cast<unsigned int>(chunk[n - 1]) >= 0xD800u &&
				   static_cast<unsigned int>(chunk[n - 1]) <= 0xDBFFu)
				{
					--n;
				}
				chunk[n] = L'\0';
				pos += n;
				const wchar_t *p = chunk;
				const size_t b = std::wcsrtombs(NULL, &p, 0, &state);
				if(b == static_cast<size_t>(-1))
					return static_cast<size_t>(-1);
				if(b > std::numeric_limits<size_t>::max() - total)
					return static_cast<size_t>(-1);
				total += b;
			}
			return total;
		}

		size_t written = 0;
		size_t pos = 0;
		while(pos < src_len && src_str[pos] != L'\0' && written < dst_len)
		{
			size_t n = 0;
			while(n < kMaxChunk && (pos + n) < src_len && src_str[pos + n] != L'\0')
			{
				chunk[n] = src_str[pos + n];
				++n;
			}
			if(n == kMaxChunk && (pos + n) < src_len && src_str[pos + n] != L'\0' &&
			   static_cast<unsigned int>(chunk[n - 1]) >= 0xD800u &&
			   static_cast<unsigned int>(chunk[n - 1]) <= 0xDBFFu)
			{
				--n;
			}
			chunk[n] = L'\0';
			const bool is_final = ((pos + n) >= src_len || src_str[pos + n] == L'\0');
			pos += n;
			const wchar_t *p = chunk;
			const size_t rem = dst_len - written;
			const size_t b = std::wcsrtombs(dst_str + written, &p, rem, &state);
			if(b == static_cast<size_t>(-1))
			{
				dst_str[0] = '\0';
				return static_cast<size_t>(-1);
			}
			written += b;
			if(p != NULL || (!is_final && written == dst_len))
			{
				if(written < dst_len)
					dst_str[written] = '\0';
				return written;
			}
		}
		if(written < dst_len)
		{
			dst_str[written] = '\0';
		}
		return written;
#endif
	}
	if(dst_str && dst_len > 0)
	{
		dst_str[0] = '\0';
	}
	return 0;
}
// 
std::wstring vfs::String::widen(char const* str, vfs::String::size_t length)
{
	std::wstring ws;
	vfs::String::size_t len = vfs::String::widen(str,length,NULL,0);
	if(len != static_cast<size_t>(-1) && len > 0)
	{
		ws.resize(len);
		vfs::String::widen(str,length,&ws[0],len);
	}
	return ws;
}
vfs::String::size_t vfs::String::widen(std::string const& src, std::wstring& dst)
{
	vfs::String::size_t len = vfs::String::widen(src.c_str(),src.length(),NULL,0);
	if(len != static_cast<size_t>(-1) && len > 0)
	{
		dst.resize(len);
		return vfs::String::widen(src.c_str(),src.length(),&dst[0],len);
	}
	return 0;
}
vfs::String::size_t vfs::String::widen(char const* src_str, size_t src_len, wchar_t* dst_str, size_t dst_len)
{
	if(src_str && src_len>0)
	{
		if(!dst_str || dst_len==0)
		{
			return mbstowcs(NULL, src_str, src_len);
		}
		return mbstowcs(dst_str, src_str, std::min<size_t>(src_len,dst_len));
	}
	return 0;
}


////////////////////////////////////////////////////////////////////
bool vfs::String::empty() const
{
	return _str.empty();
}
vfs::String::size_t vfs::String::length() const
{
	return _str.length();
}

vfs::String vfs::String::operator+(vfs::String const& str)
{
	return vfs::String(_str + str._str);
}
vfs::String vfs::String::operator+=(vfs::String const& str)
{
	_str += str._str;
	return vfs::String(_str);
}

////////////////////////////////////////////////////////////////

bool vfs::operator<(vfs::String const& s1, vfs::String const& s2)
{
	return s1._str < s2._str;
}

std::wostream& operator<<(std::wostream& out, vfs::String const& str)
{
	out.write(str.c_str(), (std::streamsize)str.length());
	return out;
}

std::wostream& operator<<(std::wostream& out, vfs::String::str_t const& str)
{
	out.write(str.c_str(), (std::streamsize)str.length());
	return out;
}

std::wostream& operator<<(std::wostream& out, const vfs::String::char_t* str)
{
	out.write(str, (std::streamsize)wcslen(str));
	return out;
}

/*****************************************************************************************/
/*****************************************************************************************/

// case IN-sensitive
bool vfs::StrCmp::Equal(const char* s1, const char* s2)
{
	_StrCmp::Advance(s1,s2);
	return _StrCmp::Equal(s1,s2);
}
bool vfs::StrCmp::Equal(std::string const& s1, std::string const& s2)
{
	const char* p1 = s1.c_str();
	const char* p2 = s2.c_str();
	_StrCmp::Advance(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::Equal(std::string const& s1, const char* s2)
{
	const char* p1 = s1.c_str();
	_StrCmp::Advance(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::Equal(const char* s1, std::string const& s2)
{
	const char* p2 = s2.c_str();
	_StrCmp::Advance(s1,p2);
	return _StrCmp::Equal(s1,p2);
}
//
bool vfs::StrCmp::Equal(const wchar_t* s1, const wchar_t* s2)
{
	_StrCmp::Advance(s1,s2);
	return _StrCmp::Equal(s1,s2);
}
bool vfs::StrCmp::Equal(std::wstring const& s1, std::wstring const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::Equal(std::wstring const& s1, const wchar_t* s2)
{
	const wchar_t* p1 = s1.c_str();
	_StrCmp::Advance(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::Equal(const wchar_t* s1, std::wstring const& s2)
{
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(s1,p2);
	return _StrCmp::Equal(s1,p2);
}
//
bool vfs::StrCmp::Equal(vfs::String const& s1, vfs::String const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::Equal(vfs::String const& s1, std::wstring const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::Equal(std::wstring const& s1, vfs::String const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::Equal(vfs::String const& s1, const wchar_t* s2)
{
	const wchar_t* p1 = s1.c_str();
	_StrCmp::Advance(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::Equal(const wchar_t* s1, vfs::String const& s2)
{
	const wchar_t* p2 = s2.c_str();
	_StrCmp::Advance(s1,p2);
	return _StrCmp::Equal(s1,p2);
}
// case Sensitive
bool vfs::StrCmp::EqualCase(const char* s1, const char* s2)
{
	_StrCmp::AdvanceCase(s1,s2);
	return _StrCmp::Equal(s1,s2);
}
bool vfs::StrCmp::EqualCase(std::string const& s1, std::string const& s2)
{
	const char* p1 = s1.c_str();
	const char* p2 = s2.c_str();
	_StrCmp::AdvanceCase(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::EqualCase(std::string const& s1, const char* s2)
{
	const char* p1 = s1.c_str();
	_StrCmp::AdvanceCase(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::EqualCase(const char* s1, std::string const& s2)
{
	const char* p2 = s2.c_str();
	_StrCmp::AdvanceCase(s1,p2);
	return _StrCmp::Equal(s1,p2);
}
//
bool vfs::StrCmp::EqualCase(const wchar_t* s1, const wchar_t* s2)
{
	_StrCmp::AdvanceCase(s1,s2);
	return _StrCmp::Equal(s1,s2);
}
bool vfs::StrCmp::EqualCase(std::wstring const& s1, std::wstring const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::EqualCase(std::wstring const& s1, const wchar_t* s2)
{
	const wchar_t* p1 = s1.c_str();
	_StrCmp::AdvanceCase(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::EqualCase(const wchar_t* s1, std::wstring const& s2)
{
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(s1,p2);
	return _StrCmp::Equal(s1,p2);
}
//
bool vfs::StrCmp::EqualCase(vfs::String const& s1, vfs::String const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::EqualCase(vfs::String const& s1, std::wstring const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::EqualCase(std::wstring const& s1, vfs::String const& s2)
{
	const wchar_t* p1 = s1.c_str();
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(p1,p2);
	return _StrCmp::Equal(p1,p2);
}
bool vfs::StrCmp::EqualCase(vfs::String const& s1, const wchar_t* s2)
{
	const wchar_t* p1 = s1.c_str();
	_StrCmp::AdvanceCase(p1,s2);
	return _StrCmp::Equal(p1,s2);
}
bool vfs::StrCmp::EqualCase(const wchar_t* s1, vfs::String const& s2)
{
	const wchar_t* p2 = s2.c_str();
	_StrCmp::AdvanceCase(s1,p2);
	return _StrCmp::Equal(s1,p2);
}

/*****************************************************************************************/
/*****************************************************************************************/

template<>
BuildString& BuildString::add<vfs::String>(vfs::String const& value)
{
	this->add(value.c_str());
	return *this;
}
template<>
BuildString& BuildString::add<std::string>(std::string const& value)
{
	this->add(vfs::String::as_utf16(value));
	return *this;
}
template<>
BuildString& BuildString::add<const char*>(const char* const& value)
{
	this->add(vfs::String::as_utf16(value));
	return *this;
}

template<>
BuildString& BuildString::operator<< <vfs::String>(vfs::String const& value)
{
	this->add(value.c_str());
	return *this;
}
template<>
BuildString& BuildString::operator<< <std::string>(std::string const& value)
{
	this->add(vfs::String::as_utf16(value));
	return *this;
}
template<>
BuildString& BuildString::operator<< <const char*>(const char* const& value)
{
	this->add(vfs::String::as_utf16(value));
	return *this;
}

