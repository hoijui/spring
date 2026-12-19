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

package com.springrts.ai.core;


import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.util.HashMap;
import java.util.Iterator;
import java.util.Map;
import java.util.Properties;
import java.util.ServiceLoader;
import org.apache.karaf.main.Main;
import org.osgi.framework.BundleException;
import org.osgi.framework.ServiceEvent;
import org.osgi.framework.ServiceListener;
import org.osgi.framework.launch.Framework;
import org.osgi.framework.launch.FrameworkFactory;
import org.slf4j.Logger;
import org.slf4j.LoggerFactory;

/**
 * Simple wrapper around an OSGi framework.
 * This class is instantiated from within native code,
 * and its methods are called from there too.
 *
 * @author	hoijui.quaero@gmail.com
 */
public class KarafHandler {

	private static final Logger LOG =
			LoggerFactory.getLogger(KarafHandler.class);

	private String propertiesFilePath;
	private Map<String, String> frameworkConfig;
	private Main frameworkHandler;

	public KarafHandler() {
		this(null);
	}

	public KarafHandler(String propertiesFilePath) {

		this.propertiesFilePath = propertiesFilePath;
		this.frameworkConfig = null;
		this.frameworkHandler = null;
	}

	public void init() {

		if (frameworkHandler != null) {
			LOG.error("Failed to start the OSGi framework: already initialized");
			return;
		}

//		frameworkConfig = createFrameworkConfig(propertiesFilePath);

		frameworkHandler = new Main(null);
		if (frameworkHandler == null) {
			return;
		}

		try {
			frameworkHandler.launch();
		} catch (Exception ex) {
			LOG.error("Failed to start the OSGi framework", ex);
			frameworkHandler = null;
			return;
		}

		try {
			Thread.sleep(2000);
		} catch (InterruptedException ex) {
			// we do not care
		}

		frameworkHandler.getFramework().getBundleContext().addServiceListener(
				new ServiceListener() {
					@Override
					public void serviceChanged(ServiceEvent event) {
						if ((event.getType() == ServiceEvent.REGISTERED)
								&& (event.getSource() != null))
						{
							System.out.println("FeaturesService event.getSource(): " + event.getSource().getClass());
						}
					}
				});
		try {
			frameworkHandler.launch();
		} catch (Exception ex) {
			LOG.error("Failed to start the OSGi framework", ex);
			frameworkHandler = null;
			return;
		}
	}

	public void shutdown() {

		if (frameworkHandler == null) {
			LOG.error("Failed to shutdown the OSGi framework: not initialized");
			return;
		}

		try {
			frameworkHandler.destroy();
			// TODO Check if this would make sense (destroy() is asynchronous)
			//framework.awaitShutdown();
		} catch (Exception ex) {
			LOG.error("Failed to shutdown the OSGi framework", ex);
		}
	}

	public static void main(String[] args) {

		KarafHandler karafHandler = new KarafHandler();
		karafHandler.init();
	}
}
