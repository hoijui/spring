/*
	Copyright (c) 2012 Robin Vobruba <hoijui.quaero@gmail.com>

	This program is free software; you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation; either version 2 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

package com.springrts.ai;

import java.util.Map;

/**
 * Represents a Skirmish AI implementation from the engines
 * or Java AI Interfaces perspective,
 * and allows to create and destroy instances of it.
 * Instances are the runtime entities that control one team each.
 * One implementation can have zero, one or many instances at any time.
 *
 * @author	hoijui.quaero@gmail.com
 */
public interface AIFactory {

	/**
	 * Returns info items for this Skirmish AI implementation.
	 * See #define AI_INTERFACE_PROPERTY_* in
	 * 'rts/ExternalAI/Interface/SAIInterfaceLibrary.h'
	 * (in the Spring RTS engine sources) for a list of common keys.
	 *
	 * @return info key-value pairs for this Skirmish AI library.
	 */
	Map<String, String> getInfos();

	/**
	 * Returns a string consisting of Lua code, that returns an options table.
	 *
	 * @return <code>null</code> for no options, otherwise
	 *   a string consisting of Lua code that returns an options table
	 */
	String getOptions();

	AI createAI(int skirmishAIID, AICallback aiCallback);
	void destroyAI(AI ai);
}
