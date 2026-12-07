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

	// Locally owned objects
	ComboBox* yearCombo;
	ComboBox* monthCombo;
	ComboBox* dayCombo;

	int yearOffset;

public:
	DateComp();
	//DateComp(int year, int month, int date);
	//
	DateComp(dateObj& date);
	virtual ~DateComp();

    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

	// ==============================================================
	// ComboBoxListener
	void comboBoxChanged (ComboBox* comboBoxThatHasChanged);
	String getDateStr();
	dateObj& getDate();
	void setDate(const dateObj& date);

private:
	void updateDays();
};

#endif /* DATECOMP_H_ */
