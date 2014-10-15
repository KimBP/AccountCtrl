/*
 * dateObj.cpp
 *
 *  Created on: 14/11/2010
 *      Author: kbp
 */

#include "dateObj.h"
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>


dateObj::dateObj()
: format_(FORMAT_D_M_Y)
, separator_(SEPARATOR_DASH)
{
	time_t t =	time(0);
	struct tm *pTm = gmtime(&t);

	date_.day = pTm->tm_mday;
	date_.month = pTm->tm_mon+1; // We go 1-12
	date_.year = pTm->tm_year + 1900;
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
	std::ostringstream strStream;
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
		strStream << std::setfill('0')
				  << std::setw(2) << date_.year << sep
				  << std::setw(2) << date_.month << sep
				  << std::setw(2) << date_.day;
		break;
	case FORMAT_Y_D_M:
	strStream << std::setfill('0')
			  << std::setw(2) << date_.year << sep
			  << std::setw(2) << date_.day << sep
			  << std::setw(2) << date_.month;
	break;
	case FORMAT_M_D_Y:
	strStream << std::setfill('0')
			  << std::setw(2) << date_.month << sep
			  << std::setw(2) << date_.day << sep
			  << std::setw(2) << date_.year;
	break;
	case FORMAT_D_M_Y:
	default:
	strStream << std::setfill('0')
	          << std::setw(2) << date_.day << sep
			  << std::setw(2) << date_.month << sep
			  << std::setw(2) << date_.year;
	break;

	}
	dateStr = strStream.str().c_str();
	return dateStr;
}

String dateObj::getMonthAsString() const
{
	switch (date_.month)
	{
	case 0: return TRANS("January"); break;
	case 1: return TRANS("February"); break;
	case 2: return TRANS("Marts"); break;
	case 3: return TRANS("April"); break;
	case 4: return TRANS("May"); break;
	case 5: return TRANS("June"); break;
	case 6: return TRANS("July"); break;
	case 7: return TRANS("August"); break;
	case 8: return TRANS("September"); break;
	case 9: return TRANS("October"); break;
	case 10: return TRANS("November"); break;
	case 11: return TRANS("December"); break;
	default: return TRANS("Illegal month"); break;
	}
}

dateObj dateObj::operator=(dateObj& rVal)
{
	date_ = rVal.date_;
	format_ = rVal.format_;
	separator_ = rVal.separator_;

	return *this;
}

bool dateObj::operator<(const dateObj& rVal) const
{
	if (date_.year < rVal.date_.year) return true;
	if (date_.year > rVal.date_.year) return false;
	// Same year then check month
	if (date_.month < rVal.date_.month) return true;
	if (date_.month > rVal.date_.month) return false;
	// Also same month then check day
	if (date_.day < rVal.date_.day) return true;
	return false; // Either same or bigger
}

bool dateObj::operator>(const dateObj& rVal) const
{
	if (date_.year > rVal.date_.year) return true;
	if (date_.year < rVal.date_.year) return false;
	// Same year then check month
	if (date_.month > rVal.date_.month) return true;
	if (date_.month < rVal.date_.month) return false;
	// Also same month then check day
	if (date_.day > rVal.date_.day) return true;
	return false; // Either same or bigger
}

bool dateObj::operator==(const dateObj& rVal) const
{
	if ((date_.year == rVal.date_.year) &&
		(date_.month == rVal.date_.month) &&
		(date_.day == rVal.date_.day)) return true;
	return false;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, const dateObj& date)
{
	emitter << YAML::Flow;
	emitter << YAML::BeginSeq;
		emitter << date.getYear() << date.getMonth() << date.getDay();
	emitter << YAML::EndSeq;

	return emitter;
}

void operator >> (const YAML::Node& node, dateObj* date)
{
	int year;
	int month;
	int day;

	node[0] >> year;
	node[1] >> month;
	node[2] >> day;
	date->setYear(year);
	date->setMonth(month);
	date->setDay(day);
}
