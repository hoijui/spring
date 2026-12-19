/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef ABSTRACT_LOGGER_H
#define ABSTRACT_LOGGER_H

#include "ILogger.h"

#include <cstdarg>

/**
 * @brief logger interface
 *TODO
 * This is the main user entry point of this logging API.
 * It is expected that logging takes place through concrete implementations
 * of this interface.
 */
class AbstractLogger
{
protected:
	virtual ~AbstractLogger() {}

public:
	virtual void Print(const char* fmt, ...) FORMAT_STRING(2);
	virtual void Print(const std::string& text);

	virtual void Flush();

protected:
	virtual void Output(const char* msg) = 0;

private:
	virtual void Printv(const char* fmt, va_list argp);
};

#endif // ABSTRACT_LOGGER_H
