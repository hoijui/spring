/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef I_LOGGER_FACTORY_H
#define I_LOGGER_FACTORY_H

class ILogger;

/**
 * Most users retrieve Logger instances through the static
 * CLoggerFactory.getLogger(string) method.
 * An instance of of this interface is bound internally with
 * CLoggerFactory class at compile time. 
 */
class ILoggerFactory
{
protected:
	virtual ~ILoggerFactory() {}

public:
	virtual ILogger* GetLogger(const char* name) = 0;
};

#endif // I_LOGGER_FACTORY_H
