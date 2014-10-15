/*
 * UnboundGroup.h
 *
 *  Created on: 27/10/2010
 *      Author: kbp
 */

#ifndef UNBOUNDGROUP_H_
#define UNBOUNDGROUP_H_

#include "includes.h"

class UnboundGroup : public GroupComponent
{
private:
	// Locally owned object
	Label *valLabel;

public:
	UnboundGroup(const String &labelText);
	virtual ~UnboundGroup();
	void setVal(int val);
	void resized();
};

#endif /* UNBOUNDGROUP_H_ */
