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
import org.osgi.framework.BundleException;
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
public class OSGiFrameworkHandler {

	private static final Logger LOG =
			LoggerFactory.getLogger(OSGiFrameworkHandler.class);

	private String propertiesFilePath;
	private Map<String, String> frameworkConfig;
	private Framework framework;

	public OSGiFrameworkHandler() {
		this(null);
	}

	public OSGiFrameworkHandler(String propertiesFilePath) {

		this.propertiesFilePath = propertiesFilePath;
		this.frameworkConfig = null;
		this.framework = null;
	}

	public void init() {

		if (framework != null) {
			LOG.error("Failed to start the OSGi framework: already initialized");
			return;
		}

		frameworkConfig = createFrameworkConfig(propertiesFilePath);

		framework = createFramework(frameworkConfig);
		if (framework == null) {
			return;
		}

		try {
			framework.start();
		} catch (BundleException ex) {
			LOG.error("Failed to start the OSGi framework", ex);
			framework = null;
		}
	}

	public void update() {

		if (framework == null) {
			LOG.error("Failed to restart the OSGi framework: not initialized");
			return;
		}

		try {
			framework.update();
			// TODO Check if this would make sense (update() is asynchronous)
			//framework.waitForStop(3000);
		} catch (BundleException ex) {
			LOG.error("Failed to update the OSGi framework", ex);
			// NOTE Carefull, because here the framework might be non-active, but still not null
		}
	}

	public void shutdown() {

		if (framework == null) {
			LOG.error("Failed to shutdown the OSGi framework: not initialized");
			return;
		}

		try {
			framework.stop();
			// TODO Check if this would make sense (stop() is asynchronous)
			//framework.waitForStop(3000);
		} catch (BundleException ex) {
			LOG.error("Failed to shutdown the OSGi framework", ex);
		}
	}

	private static Framework createFramework(Map<String, String> frameworkConfig) {

		Framework framework = null;

		Iterator<FrameworkFactory> frameworkFactoryIterator
				= ServiceLoader.load(FrameworkFactory.class).iterator();
		if (frameworkFactoryIterator.hasNext()) {
			FrameworkFactory frameworkFactory = frameworkFactoryIterator.next();
			framework = frameworkFactory.newFramework(frameworkConfig);
		} else {
			LOG.error("No OSGi framework implementation was found.");
		}

		return framework;
	}


	private static Map<String, String> createFrameworkConfig(String propertiesFilePath) {

		Map<String, String> config = new HashMap<String, String>();

		if (propertiesFilePath != null) {
			File propertiesFile = new File(propertiesFilePath);
			if (propertiesFile.exists()) {
				Properties configProperties = new Properties();
				try {
					configProperties.load(new FileInputStream(propertiesFile));
				} catch (IOException ex) {
					LOG.error("Failed to load OSGi framework properties from file.", ex);
				}

				for (Map.Entry<Object, Object> configProperty : configProperties.entrySet()) {
					config.put((String)configProperty.getKey(), (String)configProperty.getValue());
				}
			} else {
				LOG.info("OSGi framework properties file not found: {}.", propertiesFilePath);
			}
		}

		return config;
	}
}
