// Modified 2026-12-16 by the JA2 Native Port contributors: load topic-wide and section XML files independently.
// Modified 2026-11-23 by the JA2 Native Port contributors: enable JA2_NATIVE codepaths on MinGW/Windows.
// Modified 2026-10-30 by the JA2 Native Port contributors: game text as char16_t, wide string literals as char16_t (u""); see git log.
#include "LocalizedStrings.h"
#include <vector>

#include <vfs/Tools/vfs_tools.h>
#include <vfs/Tools/vfs_property_container.h>

bool g_bUseXML_Strings = false;

namespace Loc
{
	void Init(Topic t, vfs::String const& section);
	void Clear(Topic t);
	void ClearAll();

	class _Strings
	{
	public:
		_Strings() : initialized(false) {};
		bool					initialized;
		vfs::PropertyContainer	stringMap;
	};
	class _PropState
	{
	public:
		_PropState() : loaded(false) {};
		bool		loaded;
		vfs::Path	filename;
	};

	typedef std::map<vfs::String,_PropState,vfs::String::Less> tSectionState;

	static std::map<Topic, vfs::PropertyContainer>	_localizedStrings;
	static std::map<Topic, tSectionState>			_topicFiles;
};



bool Loc::AssociateWithFile(Loc::Topic t, vfs::Path const& sFilename)
{
	_topicFiles[t][u"_ALL"].filename = sFilename;
	_topicFiles[t][u"_ALL"].loaded = false;
	return true;
}

bool Loc::AssociateWithFile(Topic t, vfs::Path const& sFilename, vfs::String const& section)
{
	_topicFiles[t][section].filename = sFilename;
	_topicFiles[t][section].loaded = false;
	return false;
}


bool Loc::GetString(Loc::Topic t, vfs::String const& section, vfs::String const& key, vfs::String& value)
{
	Init(t,section);
	return _localizedStrings[t].getStringProperty(section, key, value);
}
bool Loc::GetString(Loc::Topic t, vfs::String const& section, int key, vfs::String& value)
{
	return GetString(t, section, vfs::toString<wchar_t>(key), value);
}

bool Loc::GetString(Topic t, vfs::String const& section, vfs::String const& key, vfs::String::char_t* value, vfs::UInt32 len)
{
	Init(t,section);
	return _localizedStrings[t].getStringProperty(section, key, value, len);
}
bool Loc::GetString(Topic t, vfs::String const& section, int key, vfs::String::char_t* value, vfs::UInt32 len)
{
	return GetString(t, section, vfs::toString<wchar_t>(key), value, len);
}

#if !defined(_WIN32) || defined(JA2_NATIVE)
bool Loc::GetString(Topic t, vfs::String const& section, vfs::String const& key, char16_t* value, vfs::UInt32 len)
{
	if(!value || len == 0) return false;
	std::vector<wchar_t> tmp(len, 0);
	bool ok = GetString(t, section, key, &tmp[0], len);
	vfs::UInt32 i = 0;
	for(; i + 1 < len && tmp[i]; ++i) value[i] = (char16_t)tmp[i];
	value[i] = 0;
	return ok;
}
bool Loc::GetString(Topic t, vfs::String const& section, int key, char16_t* value, vfs::UInt32 len)
{
	return GetString(t, section, vfs::toString<wchar_t>(key), value, len);
}
#endif

vfs::String const& Loc::GetString(Topic t, vfs::String const& section, vfs::String const& key)
{
	Init(t,section);
	return _localizedStrings[t].getStringProperty(section, key);
}
vfs::String const& Loc::GetString(Topic t, vfs::String const& section, int key)
{
	return GetString(t,section,vfs::toString<wchar_t>(key));
}



void Loc::Init(Topic t, vfs::String const& section)
{
	auto topic = _topicFiles.find(t);
	if(topic == _topicFiles.end())
		return;

	auto& files = topic->second;
	auto all = files.find(u"_ALL");
	if(all != files.end() && !all->second.loaded && !all->second.filename.empty())
	{
		vfs::PropertyContainer::TagMap tags;
		_localizedStrings[t].initFromXMLFile(all->second.filename, tags);
		all->second.loaded = true;
	}

	auto specific = files.find(section);
	if(specific != files.end() && !specific->second.loaded && !specific->second.filename.empty())
	{
		vfs::PropertyContainer::TagMap tags;
		_localizedStrings[t].initFromXMLFile(specific->second.filename, tags);
		specific->second.loaded = true;
	}
}

void Loc::Clear(Topic t)
{
	_localizedStrings[t].clearContainer();
	tSectionState::iterator it = _topicFiles[t].begin();
	for(; it != _topicFiles[t].end(); ++it)
	{
		it->second.loaded = false;
	}

}

void Loc::ClearAll()
{
	std::map<Topic, tSectionState>::iterator sit = _topicFiles.begin();
	for(; sit != _topicFiles.end(); ++sit)
	{
		tSectionState::iterator it = sit->second.begin();
		for(; it != sit->second.end(); ++it)
		{
			it->second.loaded = false;
		}
	}
	_localizedStrings.clear();
}




