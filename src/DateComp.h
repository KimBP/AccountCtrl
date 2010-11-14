/*
 * DateComp.h
 *
 *  Created on: 14/11/2010
 *      Author: kbp
 */

#ifndef DATECOMP_H_
#define DATECOMP_H_

#include "includes.h"
#include "dateObj.h"

class DateComp : public Component,
				 public ComboBoxListener
{
private:
	dateObj date_;
public:
	DateComp();
	DateComp(int year, int month, int date);

	virtual ~DateComp();


};

#endif /* DATECOMP_H_ */
