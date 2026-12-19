/*
	Copyright (c) 2009 Robin Vobruba <hoijui.quaero@gmail.com>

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

package com.springrts.ai.util.impl;


import com.springrts.ai.util.Util;
import java.awt.Color;
import org.apache.felix.scr.annotations.Component;
import org.apache.felix.scr.annotations.Service;

/**
 * Utility service implementation.
 *
 * @author	hoijui.quaero@gmail.com
 */
@Component
@Service(Util.class)
public class UtilImpl implements Util {

	public UtilImpl() {}

	@Override
	public short[] toShort3Array(final Color color) {

		short[] shortArr = new short[3];

		shortArr[0] = (short) color.getRed();
		shortArr[1] = (short) color.getGreen();
		shortArr[2] = (short) color.getBlue();

		return shortArr;
	}

	@Override
	public Color toColor(final short[] shortArr) {

		Color color = new Color(
				(int) shortArr[0],
				(int) shortArr[1],
				(int) shortArr[2]
				);

		return color;
	}
}
