/*
 * dateObj.cpp
 *
 *  Created on: 14/11/2010
 *      Author: kbp
 */

#include "dateObj.h"
#include <ctime>

dateObj::dateObj()
: format_(FORMAT_D_M_Y)
, separator_(SEPARATOR_DASH)
{
	time_t t =	time(0);
	struct tm *pTm = gmtime(&t);

	date_.day = pTm->tm_mday;
	date_.month = pTm->tm_mon+1; // We go 1-12
	date_.year = pTm->tm_year - 100; // We go from 2000
}

dateObj::dateObj(dateType date)
: format_(FORMAT_D_M_Y)
, separator_(SEPARATOR_DASH)
, date_(date)
{

}

dateObj::~dateObj() {
}


void dateObj::setYear(int year)
{
	date_.year = year;
}
void dateObj::setMonth(int month)
{
	date_.month = month;
}
void dateObj::setDay(int day)
{
	date_.day = day;
}
void dateObj::setDate(dateType date)
{
	date_ = date;
}

int dateObj::getYear() const
{
	return date_.year;
}
int dateObj::getMonth() const
{
	return date_.month;
}
int dateObj::getDay() const
		{
	return date_.day;
		}
dateObj::dateType dateObj::getDate() const
{
	return date_;
}

void dateObj::setFormat(formatType format)
{
	format_ = format;
}
void dateObj::setSeparator(separatorType separator)
{
	separator_ = separator;
}

String dateObj::getDateAsString() const
{
	String sep;
	String dateStr;

	switch (separator_)
	{
	case SEPARATOR_DASH: sep = T("-"); break;
	case SEPARATOR_SLASH: sep = T("/"); break;
	case SEPARATOR_COLON: sep = T(":"); break;
	default: sep = T("-"); break;
	}

	switch (format_)
	{
	case FORMAT_Y_M_D:
		dateStr = String (date_.year) + sep +
				  String (date_.month) + sep +
				  String (date_.day);
		break;
	case FORMAT_Y_D_M:
	dateStr = String (date_.year) + sep +
			  String (date_.day) + sep +
			  String (date_.month);
	break;
	case FORMAT_M_D_Y:
	dateStr = String (date_.month) + sep +
			  String (date_.day) + sep +
			  String (date_.year);
	break;
	case FORMAT_D_M_Y:
	default:
	dateStr = String (date_.day) + sep +
			  String (date_.month) + sep +
			  String (date_.year);
	break;

	}
	return dateStr;
}
