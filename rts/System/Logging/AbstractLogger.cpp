/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#include "StdAfx.h"

#include "LogOutput.h"

#include <assert.h>
#include <iostream>
#include <fstream>
#include <string.h>
#include <boost/thread/recursive_mutex.hpp>

#ifdef _MSC_VER
#include <windows.h>
#endif

#include "lib/gml/gml.h"
#include "Sim/Misc/GlobalSynced.h"
#include "Game/GameVersion.h"
#include "System/Util.h"
#include "System/float3.h"
#include "System/ConfigHandler.h"
#include "System/FileSystem/FileSystemHandler.h"
#include "System/mmgr.h"

#include <string>
#include <vector>

/******************************************************************************/
/******************************************************************************/


static const int BUFFER_SIZE = 2048;


void CLogOutput::Output(const CLogSubsystem& subsystem, const std::string& str)
{
	GML_STDMUTEX_LOCK(log); // Output

	std::string msg;

#if !defined UNITSYNC && !defined DEDICATED
	if (gs) {
		msg += IntToString(gs->frameNum, "[f=%07d] ");
	}
#endif
	if (subsystem.name && *subsystem.name) {
		msg += ("[" + std::string(subsystem.name) + "] ");
	}

	msg += str;

	if (!initialized) {
		ToStdout(subsystem, msg);
		preInitLog().push_back(PreInitLogEntry(&subsystem, msg));
		return;
	}

	if (!subsystem.enabled) return;

	// Output to subscribers
	if (subscribersEnabled) {
		std::vector<ILogSubscriber*>::iterator lsi;
		for (lsi = subscribers.begin(); lsi != subscribers.end(); ++lsi) {
			(*lsi)->NotifyLogMsg(subsystem, msg);
		}
	}

#ifdef _MSC_VER
	int index = strlen(str.c_str()) - 1;
	bool newline = ((index < 0) || (str[index] != '\n'));
	OutputDebugString(msg.c_str());
	if (newline) {
		OutputDebugString("\n");
	}
#endif // _MSC_VER

	ToFile(subsystem, msg);

	ToStdout(subsystem, msg);
}


void CLogOutput::SetLastMsgPos(const float3& pos)
{
	GML_STDMUTEX_LOCK(log); // SetLastMsgPos

	if (subscribersEnabled) {
		std::vector<ILogSubscriber*>::iterator lsi;
		for (lsi = subscribers.begin(); lsi != subscribers.end(); ++lsi) {
			(*lsi)->SetLastMsgPos(pos);
		}
	}
}



void CLogOutput::AddSubscriber(ILogSubscriber* ls)
{
	GML_STDMUTEX_LOCK(log); // AddSubscriber

	subscribers.push_back(ls);
}

void CLogOutput::RemoveSubscriber(ILogSubscriber *ls)
{
	GML_STDMUTEX_LOCK(log); // RemoveSubscriber

	subscribers.erase(std::find(subscribers.begin(), subscribers.end(), ls));
}



void CLogOutput::SetSubscribersEnabled(bool enabled) {
	subscribersEnabled = enabled;
}

bool CLogOutput::IsSubscribersEnabled() const {
	return subscribersEnabled;
}



// ----------------------------------------------------------------------
// Printing functions
// ----------------------------------------------------------------------

void CLogOutput::Print(CLogSubsystem& subsystem, const char* fmt, ...)
{
	// if logOutput isn't initialized then subsystem.enabled still has it's default value
	if (initialized && !subsystem.enabled) return;

	va_list argp;

	va_start(argp, fmt);
	Printv(subsystem, fmt, argp);
	va_end(argp);
}


void CLogOutput::Printv(CLogSubsystem& subsystem, const char* fmt, va_list argp)
{
	// if logOutput isn't initialized then subsystem.enabled still has it's default value
	if (initialized && !subsystem.enabled) return;

	char text[BUFFER_SIZE];

	VSNPRINTF(text, sizeof(text), fmt, argp);
	Output(subsystem, std::string(text));
}


void CLogOutput::Print(const char* fmt, ...)
{
	va_list argp;

	va_start(argp, fmt);
	Printv(LOG_DEFAULT, fmt, argp);
	va_end(argp);
}


void CLogOutput::Print(const std::string& text)
{
	Output(LOG_DEFAULT, text);
}


void CLogOutput::Prints(const CLogSubsystem& subsystem, const std::string& text)
{
	Output(subsystem, text);
}


CLogSubsystem& CLogOutput::GetDefaultLogSubsystem()
{
	return LOG_DEFAULT;
}



void CLogOutput::ToStdout(const CLogSubsystem& subsystem, const std::string& message)
{
	if (message.empty()) {
		return;
	}

	const bool newline = (message.at(message.size() -1) != '\n');

	std::cout << message;
	if (newline)
		std::cout << std::endl;
#ifdef DEBUG
	// flushing may be bad for in particular dedicated server performance
	// crash handler should cleanly close the log file usually anyway
	else
		std::cout.flush();
#endif
}

void CLogOutput::ToFile(const CLogSubsystem& subsystem, const std::string& message)
{
	if (message.empty() || (filelog == NULL)) {
		return;
	}

	const bool newline = (message.at(message.size() -1) != '\n');

	(*filelog) << message;
	if (newline)
		(*filelog) << std::endl;
#ifdef DEBUG
	// flushing may be bad for in particular dedicated server performance
	// crash handler should cleanly close the log file usually anyway
	else
		filelog->flush();
#endif
}
