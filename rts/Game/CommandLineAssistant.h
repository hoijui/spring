/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _COMMAND_LINE_ASSISTANT_H
#define _COMMAND_LINE_ASSISTANT_H

#include <string>
#include <vector>
#include <map>

class ICommandLineSyntaxTypeHandler;
class CCommandLineSyntax;


/**
 * Collects possible command-line syntaxes, and supplies helper methods to deal
 * with them.
 */
class CCommandLineAssistant
{
public:
	CCommandLineAssistant();

	/**
	 * Assembles a list of strings that might follow the current line.
	 */
	std::vector<std::string> AssembleFollowUps(const std::string& currentLine);

	/**
	 * Registers a command-line syntax type handler.
	 * @param typeHandler has to be new'ed and will be deleted internally
	 */
	void AddTypeHandler(ICommandLineSyntaxTypeHandler* typeHandler);
	/**
	 * Deregisters a command-line syntax type handler.
	 */
	void RemoveTypeHandler(const std::string& type);

	/**
	 * Registers a command-line syntax.
	 */
	void AddSyntax(const CCommandLineSyntax& syntax);
	/**
	 * Deregisters a command-line syntax.
	 */
	//void RemoveSyntax(const ???& syntax);

private:
	std::map<std::string, const ICommandLineSyntaxTypeHandler*> typeHandlers;
	std::vector<CCommandLineSyntax> syntaxes;
};

#endif // _COMMAND_LINE_ASSISTANT_H
