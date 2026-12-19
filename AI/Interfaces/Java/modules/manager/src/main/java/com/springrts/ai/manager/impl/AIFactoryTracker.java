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

import com.springrts.ai.AIFactory;
import org.osgi.framework.BundleContext;
import org.osgi.util.tracker.ServiceTracker;

/**
 * Manages AI implementations and instances.
 *
 * @author	hoijui.quaero@gmail.com
 */
public class AIFactoryTracker extends ServiceTracker  {

	/**
	 * Constructs a tracker that uses the specified bundle context to
	 * track services and notifies the specified application object about
	 * changes.
	 * @param context The bundle context to be used by the tracker.
	 */
	public AIFactoryTracker(BundleContext context) {
		super(context, AIFactory.class.getName(), null);
	}
}
