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

package com.springrts.ai.manager;

import com.springrts.ai.AIFactory;
import java.util.Map;

/**
 * Container for runtime management related things pertaining to a single
 * Skirmish AI implementation/library.
 *
 * @author	hoijui.quaero@gmail.com
 */
public interface Implementation {

	ImplementationSpecifier getSpecifier();
	Map<Integer, Instance> getInstances();

	/**
	 * Returns the factory instance of this Skirmish AI implementation/library.
	 * @return the factory used to create and destroy AI instances
	 */
	AIFactory getFactory();
}
