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
    addAndMakeVisible(yearCombo = new ComboBox(T("yearCombo")));
    int year = date_.getYear();
    yearOffset = year - 3;
	for(int i=0; i < 7;i++)
	{
		yearCombo->addItem(String(i+yearOffset),i+1);
	}
	yearCombo->setSelectedId(date_.getYear()+1-yearOffset);
    yearCombo->setWantsKeyboardFocus(true);
    yearCombo->addListener(this);

    addAndMakeVisible(monthCombo = new ComboBox(T("monthCombo")));
	for(int i=1; i <= 12;i++)
	{
		monthCombo->addItem(String(i),i);
	}
	monthCombo->setSelectedId(date_.getMonth());
    monthCombo->setWantsKeyboardFocus(true);
    monthCombo->addListener(this);

    addAndMakeVisible(dayCombo = new ComboBox(T("dayCombo")));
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

/*
DateComp::DateComp(int year, int month, int date)
{
	date_.setYear(year);
	date_.setMonth(month);
	date_.setDate(date);
}

DateComp::DateComp(dateObj& date)
{
	date_ = date;
}
*/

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
	  DBG("Year Changed")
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


void DateComp::updateDays()
{
	dayCombo->setItemEnabled(29,true);
	dayCombo->setItemEnabled(30,true);
	dayCombo->setItemEnabled(31,true);
	DBG(T("UpdateDays: "));
	DBG(T("      Year: ")+String(date_.getYear()));
	DBG(T("     Month: ")+String(date_.getMonth()));
	DBG(T("       Day: ")+String(date_.getDay()));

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
