/*
 * DateComp.cpp
 *
 *  Created on: 14/11/2010
 *      Author: kbp
 */

#include "DateComp.h"

DateComp::DateComp()
: yearOffset(0)
{
    addAndMakeVisible(yearCombo = new ComboBox("yearCombo"));
    int year = date_.getYear();
    yearOffset = year - 3;
	for(int i=0; i < 7;i++)
	{
		yearCombo->addItem(String(i+yearOffset),i+1);
	}
	yearCombo->setSelectedId(date_.getYear()+1-yearOffset);
    yearCombo->setWantsKeyboardFocus(true);
    yearCombo->addListener(this);

    addAndMakeVisible(monthCombo = new ComboBox("monthCombo"));
	for(int i=1; i <= 12;i++)
	{
		monthCombo->addItem(String(i),i);
	}
	monthCombo->setSelectedId(date_.getMonth());
    monthCombo->setWantsKeyboardFocus(true);
    monthCombo->addListener(this);

    addAndMakeVisible(dayCombo = new ComboBox("dayCombo"));
	for(int i=1; i <= 31;i++)
	{
		dayCombo->addItem(String(i),i);
	}
	dayCombo->setSelectedId(date_.getDay());
    dayCombo->setWantsKeyboardFocus(true);
    dayCombo->addListener(this);
	updateDays();

	setVisible(true);
}

DateComp::~DateComp() {
	  deleteAndZero(yearCombo);
	  deleteAndZero(monthCombo);
	  deleteAndZero(dayCombo);
}

void DateComp::paint (Graphics& g)
{

}
void DateComp::resized()
{
	static const int boundary = 10;
	int comboWidth = (getWidth() - 4*boundary)/3;

	yearCombo->setBounds(boundary,0,comboWidth, getHeight());
	monthCombo->setBounds(comboWidth+2*boundary,0,comboWidth, getHeight());
	dayCombo->setBounds(2*comboWidth+3*boundary,0,comboWidth, getHeight());

}

void DateComp::visibilityChanged()
{

}

// ==============================================================
// ComboBoxListener
void DateComp::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
  if (comboBoxThatHasChanged == yearCombo)
  {
	  date_.setYear(yearCombo->getSelectedId()-1+yearOffset);
	  updateDays();
  }
  else if (comboBoxThatHasChanged == monthCombo)
  {
	  date_.setMonth(monthCombo->getSelectedId());
	  updateDays();
  }
  else if (comboBoxThatHasChanged == dayCombo)
  {
	  date_.setDay(dayCombo->getSelectedId());
  }
}

String DateComp::getDateStr()
{
	return date_.getDateAsString();
}
dateObj& DateComp::getDate()
{
	return date_;
}

void DateComp::setDate(const dateObj& date)
{
	date_.setDate(date.getDate());

	// The year list may need to grow to hold the year
	const int year = date_.getYear();
	const int first = jmin(yearOffset, year);
	const int last = jmax(yearOffset + yearCombo->getNumItems() - 1, year);
	if (first != yearOffset || last != yearOffset + yearCombo->getNumItems() - 1)
	{
		yearOffset = first;
		yearCombo->clear(dontSendNotification);
		for (int y = first; y <= last; y++)
		{
			yearCombo->addItem(String(y), y + 1 - yearOffset);
		}
	}
	yearCombo->setSelectedId(year + 1 - yearOffset, dontSendNotification);
	monthCombo->setSelectedId(date_.getMonth(), dontSendNotification);
	dayCombo->setSelectedId(date_.getDay(), dontSendNotification);
	updateDays();
}

void DateComp::updateDays()
{
	dayCombo->setItemEnabled(29,true);
	dayCombo->setItemEnabled(30,true);
	dayCombo->setItemEnabled(31,true);

	int month = date_.getMonth();
	if (month == 2 || month == 4 || month == 6 || month == 9 || month == 11)
	{
		dayCombo->setItemEnabled(31, false);
	}
	if (month == 2)
	{
		dayCombo->setItemEnabled(30, false);
		int year = date_.getYear();
		if (year % 4 != 0)
		{ // not leap year
			dayCombo->setItemEnabled(29, false);
		}
	}
}
