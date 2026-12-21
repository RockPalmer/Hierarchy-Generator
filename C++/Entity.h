#ifndef _ENTITY_H_
#define _ENTITY_H_

#include "Reference.h"

struct Entity {
	NameList nameList;
	bool hasArguments;
	ArgumenList arguments;
	Intersection inheritanceList;

	Entity(const size_t id,const bool hasArguments);
};

bool operator<(const Entity& v1,const Entity& v2);
bool operator<=(const Entity& v1,const Entity& v2);
bool operator>(const Entity& v1,const Entity& v2);
bool operator>=(const Entity& v1,const Entity& v2);
bool operator==(const Entity& v1,const Entity& v2);
bool operator!=(const Entity& v1,const Entity& v2);

#endif