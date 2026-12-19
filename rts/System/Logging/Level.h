/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef LOG_LEVEL_H
#define LOG_LEVEL_H

enum LogLevel {
	LOG_LEVEL_ALL   = 0, ///< The ALL has the lowest possible rank and is intended to turn on all logging.
	LOG_LEVEL_TRACE = 1, ///< The TRACE Level designates finer-grained informational events than the DEBUG
	LOG_LEVEL_DEBUG = 2, ///< The DEBUG Level designates fine-grained informational events that are most useful to debug an application.
	LOG_LEVEL_INFO  = 3, ///< The INFO level designates informational messages that highlight the progress of the application at coarse-grained level.
	LOG_LEVEL_WARN  = 4, ///< The WARN level designates potentially harmful situations.
	LOG_LEVEL_ERROR = 5, ///< The ERROR level designates error events that might still allow the application to continue running.
	LOG_LEVEL_FATAL = 6, ///< The FATAL level designates very severe error events that will presumably lead the application to abort.
	LOG_LEVEL_OFF   = 7  ///< The OFF has the highest possible rank and is intended to turn off logging.
};

#endif // LOG_LEVEL_H
