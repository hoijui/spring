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

package com.springrts.ai.manager.impl;

import com.springrts.ai.manager.Implementation;
import com.springrts.ai.manager.ImplementationSpecifier;
import com.springrts.ai.manager.Implementations;
import java.util.Map;
import org.apache.felix.scr.annotations.Component;
import org.apache.felix.scr.annotations.Service;

/**
 * Manages AI implementations and instances.
 *
 * @author	hoijui.quaero@gmail.com
 */
@Component
@Service(Implementations.class)
public class ImplementationsImpl implements Implementations  {

	@Override
	public Map<ImplementationSpecifier, Implementation> getImplementations() {
		throw new UnsupportedOperationException("Not supported yet.");
	}
}
