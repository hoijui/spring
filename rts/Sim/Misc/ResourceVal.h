/* This file is part of the Spring engine (GPL v2 or later), see LICENSE.html */

#ifndef _RESOURCE_VAL_H_
#define _RESOURCE_VAL_H_

#include "Sim/Misc/ResourceHandler.h"
#include "Sim/Misc/ResourceEventListener.h"

// use std::vector if resourceIds are continous, std::map otherwise
#define RESOURCE_VAL_USING_VECTOR

#ifdef RESOURCE_VAL_USING_VECTOR
#include <vector>
#include <cassert>
#else
#include <map>
#endif

template<typename T>
class ResourceVal
#ifdef RESOURCE_VAL_USING_VECTOR
	: public std::vector<T>
#else
	: public std::map<size_t, T>
#endif
	, public IResourceEventListener
{
	public:
		ResourceVal(T defValue) {
			defVal = defValue;
			resourceHandler->AddListener(this);
		}
		~ResourceVal() {
			resourceHandler->RemoveListener(this);
		}

		inline void SetDefValue(T defValue) {
			defVal = defValue;
		}
		inline T GetDefValue() const {
			return defVal;
		}

		virtual inline void ResourceAdded(size_t resourceId) {
			this[resourceId] = defVal;
		}
		virtual inline void ResourceRemoved(size_t resourceId) {
#ifdef RESOURCE_VAL_USING_VECTOR
			assert(this->size() > 0);
			assert((resourceId + 1) == this->size());
			this->resize(this->size()-1);
#else
			this->erase(resourceId);
#endif
		}

	private:
		T defVal;
};

#ifdef RESOURCE_VAL_USING_VECTOR
	#undef RESOURCE_VAL_USING_VECTOR
#endif

#endif // _RESOURCE_VAL_H_
