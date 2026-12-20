// Modified 2026-12-16 by the JA2 Native Port contributors: format log timestamps before widening them to UTF-16.
// Modified 2026-11-08, 2026-11-24 by the JA2 Native Port contributors: screen log buffer and logger() prefix built as std::basic_stringstream<char16_t> (STR16 domain, A-D2) - also fixes u"" literals formatting as pointer addresses in the wide stream; _logs non-static member on Logger singleton.
// Modified 2026-10-30 by the JA2 Native Port contributors: flushAll for the fatal exit (B-D9)
#include "sgp_logger.h"
#include "DEBUG.H"
#include "Font Control.h"

#include "message.h"
#include <cstdio>
#include <iostream>

static inline void flush_screen(std::basic_stringstream<char16_t>& stream)
{
	std::u16string str = stream.str();
	if(!str.empty())
	{
		ScreenMsg(MSG_FONT_YELLOW, 255, (STR16)str.c_str());
	}
}

int sgp::Logger::_next_log_id = -1;

sgp::Logger::Logger()
{
#if defined(USE_VFS)
	connectFile(this->createLogger(), u"game_log.log", false, sgp::Logger::FLUSH_ON_ENDL);
#endif
}

sgp::Logger::~Logger()
{
}

sgp::Logger& sgp::Logger::instance()
{
	static Logger _logger;
	return _logger;
}

bool sgp::Logger::init()
{
	return true;
}

bool sgp::Logger::shutdown()
{
	for(::size_t i=0; i < _logs.size(); ++i)
	{
#if defined(USE_VFS)
		disconnectFile(i);
#endif
		disconnectStream(i);
		disconnectScreen(i);
	}
	return true;
}

sgp::Logger_ID sgp::Logger::createLogger()
{
	_logs.push_back(sgp::Logger::LogData());
	Logger_ID id = _logs.size() - 1;
	_logs[id].timer.startTimer();
	return id;
}

sgp::Logger::FlushMode sgp::Logger::flushMode(sgp::Logger_ID id)
{
	sgp::Logger::FlushMode fmode = (sgp::Logger::FlushMode)-1;
	if(id >= 0 && id < _logs.size())
	{
		if(_logs[id].file)
		{
			vfs::Log::EFlushMode fm = _logs[id].file->flushMode();

			if     (fm == vfs::Log::FLUSH_ON_DELETE)   fmode = sgp::Logger::FLUSH_ON_DELETE;
			else if(fm == vfs::Log::FLUSH_IMMEDIATELY) fmode = sgp::Logger::FLUSH_IMMIDIATELY;
			else if(fm == vfs::Log::FLUSH_BUFFER)      fmode = sgp::Logger::FLUSH_FULL_BUFFER;
			else if(fm == vfs::Log::FLUSH_ON_ENDL)     fmode = sgp::Logger::FLUSH_ON_ENDL;
		}
	}
	return fmode;
}

void sgp::Logger::flushMode(sgp::Logger_ID id, sgp::Logger::FlushMode fmode)
{
	if(id >= 0 && id < _logs.size())
	{
		vfs::Log::EFlushMode fm;
		if     (fmode == sgp::Logger::FLUSH_ON_DELETE)   fm = vfs::Log::FLUSH_ON_DELETE;
		else if(fmode == sgp::Logger::FLUSH_IMMIDIATELY) fm = vfs::Log::FLUSH_IMMEDIATELY;
		else if(fmode == sgp::Logger::FLUSH_FULL_BUFFER) fm = vfs::Log::FLUSH_BUFFER;
		else if(fmode == sgp::Logger::FLUSH_ON_ENDL)     fm = vfs::Log::FLUSH_ON_ENDL;
		else								             fm = vfs::Log::FLUSH_IMMEDIATELY;

		if(_logs[id].file)
		{
			_logs[id].file->releaseFile();
			_logs[id].file->flushMode(fm);
		}
	}
}


#if defined(USE_VFS)
void sgp::Logger::connectFile(sgp::Logger_ID id, vfs::Path const& log_file, bool append, FlushMode fmode)
{
	if(id >= 0 && id < _logs.size())
	{
		vfs::Log::EFlushMode fm;
		if     (fmode == sgp::Logger::FLUSH_ON_DELETE)   fm = vfs::Log::FLUSH_ON_DELETE;
		else if(fmode == sgp::Logger::FLUSH_IMMIDIATELY) fm = vfs::Log::FLUSH_IMMEDIATELY;
		else if(fmode == sgp::Logger::FLUSH_FULL_BUFFER) fm = vfs::Log::FLUSH_BUFFER;
		else if(fmode == sgp::Logger::FLUSH_ON_ENDL)     fm = vfs::Log::FLUSH_ON_ENDL;
		else                                             fm = vfs::Log::FLUSH_IMMEDIATELY;

		_logs[id].file = vfs::Log::create(log_file,append,fm);
	}
}
void sgp::Logger::disconnectFile(sgp::Logger_ID id)
{
	if(id >= 0 && id < _logs.size())
	{
		if(_logs[id].file)
		{
			_logs[id].file->destroy();
			_logs[id].file = NULL;
		}
	}
}
#endif

void sgp::Logger::connectStream(sgp::Logger_ID id, std::ostream& stream)
{
	if(id >= 0 && id < _logs.size())
	{
		_logs[id].stream = &std::wcout;
	}
}
void sgp::Logger::disconnectStream(sgp::Logger_ID id)
{
	if(id >= 0 && id < _logs.size())
	{
		_logs[id].stream = NULL;
	}
}

void sgp::Logger::connectScreen(sgp::Logger_ID id)
{
	if(id >= 0 && id < _logs.size())
	{
		if(_logs[id].screen)
		{
			disconnectScreen(id);
		}
		_logs[id].screen = new std::basic_stringstream<char16_t>;
	}
}
void sgp::Logger::disconnectScreen(sgp::Logger_ID id)
{
	if(id >= 0 && id < _logs.size())
	{
		if(_logs[id].screen)
		{
			flush_screen(*_logs[id].screen);
			delete _logs[id].screen;
			_logs[id].screen = NULL;
		}
	}
}


//#if defined(USE_VFS)
//int sgp::Logger::createLogger(vfs::Path const& log_file, bool append, FlushMode fp)
//{
//	vfs::Log::EFlushMode fm;
//	if(fp == sgp::Logger::FLUSH_ON_DELETE) fm = vfs::Log::FLUSH_ON_DELETE;
//	else if(fp == sgp::Logger::FLUSH_IMMIDIATELY) fm = vfs::Log::FLUSH_IMMEDIATELY;
//	else if(fp == sgp::Logger::FLUSH_FULL_BUFFER) fm = vfs::Log::FLUSH_BUFFER;
//	else if(fp == sgp::Logger::FLUSH_ON_ENDL) fm = vfs::Log::FLUSH_ON_ENDL;
//	else fm = vfs::Log::FLUSH_IMMEDIATELY;
//
//	_logs.push_back(STimeLog());
//	_next_log_id++;
//	_logs[_next_log_id]._log = vfs::Log::create(log_file,append,fm);
//	_logs[_next_log_id]._timer.startTimer();
//	return _next_log_id;
//}
//#endif

sgp::Logger::LogInstance sgp::Logger::logger(sgp::Logger_ID id)
{
	if(id < _logs.size())
	{
#if defined(USE_VFS)
		char buf[64];
		std::snprintf(buf, sizeof(buf), "[%g] : ", _logs[id].timer.running());
		std::u16string str;
		for(const char *p = buf; *p; ++p)
			str.push_back(static_cast<char16_t>(static_cast<unsigned char>(*p)));

		LogData& ld = _logs[id];
		if(ld.file) {
			(*ld.file).lock();
			(*ld.file) << str;
		}
		if(ld.stream) {
			(*ld.stream) << str;
		}
		if(ld.screen) {
			(*ld.screen) << str;
		}
#endif
		return sgp::Logger::LogInstance(&ld);
	}
	SGP_THROW(u"Unknown log id");
}

template <>
sgp::Logger::LogInstance& sgp::Logger::LogInstance::operator<< <sgp::_flush>(sgp::_flush const& e)
{
	if(_log.file)
	{
#if defined(USE_VFS)
		(*_log.file).flush();
		(*_log.file).unlock();
#endif
	}
	if(_log.stream)
	{
		(*_log.stream).flush();
	}
	if(_log.screen)
	{
		flush_screen(*_log.screen);
	}
	return *this;
}

template <>
sgp::Logger::LogInstance& sgp::Logger::LogInstance::operator<< <sgp::_endl>(sgp::_endl const& e)
{
	if(_log.file)
	{
#if defined(USE_VFS)
		(*_log.file) << vfs::Log::endl;
		if(_log.file->flushMode() == vfs::Log::FLUSH_ON_ENDL)
		{
			(*_log.file).flush();
		}
		(*_log.file).unlock();
#endif
	}
	if(_log.stream)
	{
		(*_log.stream) << std::endl;
		(*_log.stream).flush();
	}
	if(_log.screen)
	{
		flush_screen(*_log.screen);
	}
	return *this;
}
template <>
sgp::Logger::LogInstance& sgp::Logger::LogInstance::operator<< <sgp::_lock>(sgp::_lock const& l)
{
#if defined(USE_VFS)
	_log.file->lock();
#endif
	return *this;
}

#ifdef JA2_NATIVE
// B-D9: ja2n_fatal_exit() leaves with _exit(1), so FLUSH_ON_DELETE logs (vfs.log, ERROR_REPORT...) would be lost.
void sgp::Logger::flushAll()
{
	for(::size_t i=0; i < _logs.size(); ++i)
	{
		try
		{
#if defined(USE_VFS)
			if(_logs[i].file) _logs[i].file->flush();
#endif
			if(_logs[i].stream) _logs[i].stream->flush();
		}
		catch(...)
		{
		}
	}
}

extern "C" void ja2n_flush_logs() { sgp::Logger::instance().flushAll(); }
#endif
