/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef I_LOGGER_H
#define I_LOGGER_H

//#include <cstdarg>
#include <string>

// format string error checking
#ifdef __GNUC__
	#define FORMAT_STRING(numArgs) \
			__attribute__((format(printf, numArgs, numArgs + 1)))
#else
	#define FORMAT_STRING(numArgs)
#endif

/**
 * @brief logger interface
 *
 * This is the main user entry point of this logging API.
 * It is expected that logging takes place through concrete implementations
 * of this interface.
 */
class ILogger
{
protected:
	virtual ~ILogger() {}

public:
	virtual void Print(const char* fmt, ...) = 0 FORMAT_STRING(2);
	virtual void Print(const std::string& text) = 0;
	//virtual void Printv(const char* fmt, va_list argp) = 0;

	virtual void Flush() = 0;
};

// Note: this will be needed by concrete implementations too
//#undef FORMAT_STRING

#endif // I_LOGGER_H
