#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "Reference.h"

struct Entity {
	size_t id;
	bool hasArguments;
	ArgumenList arguments;

	Entity(const size_t id,const bool hasArguments);
};

bool operator<(const Entity& v1,const Entity& v2);
bool operator<=(const Entity& v1,const Entity& v2);
bool operator>(const Entity& v1,const Entity& v2);
bool operator>=(const Entity& v1,const Entity& v2);
bool operator==(const Entity& v1,const Entity& v2);
bool operator!=(const Entity& v1,const Entity& v2);

#endif