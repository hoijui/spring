/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _RESOURCE_EVENT_LISTENER_H_
#define _RESOURCE_EVENT_LISTENER_H_

class IResourceEventListener {
	public:
		// Synced events
		virtual void ResourceAdded(size_t resourceId) {};
		/**
		 * As it is not possible to remove a once added resource yet,
		 * this will never be called.
		 */
		virtual void ResourceRemoved(size_t resourceId) {};
};

#endif // _RESOURCE_EVENT_LISTENER_H_
