/*
 * dateObj.h
 *
 *  Created on: 14/11/2010
 *      Author: kbp
 */

#ifndef DATEOBJ_H_
#define DATEOBJ_H_

#include "yaml.h"
#include "includes.h"

class dateObj
{
public:
	typedef struct
	{
		int year;
		int month;
		int day;
	} dateType;

	typedef enum {
		FORMAT_Y_M_D,
		FORMAT_Y_D_M,
		FORMAT_M_D_Y,
		FORMAT_D_M_Y
	} formatType;

	typedef enum {
		SEPARATOR_DASH,
		SEPARATOR_SLASH,
		SEPARATOR_COLON
	} separatorType;

private:
	dateType date_;
	formatType format_;
	separatorType separator_;

public:
	dateObj();
	dateObj(dateType date);
	virtual ~dateObj();

	void setYear(int year);
	void setMonth(int month);
	void setDay(int day);
	void setDate(dateType date);

	int getYear(void) const;
	int getMonth(void) const;
	int getDay(void) const;
	dateType getDate(void) const;
	String getDateAsString() const;
    String getMonthAsString() const;

	void setFormat(formatType format);
	void setSeparator(separatorType separator);
	dateObj operator=(dateObj& rVal);
	bool operator<(const dateObj& rVal) const;
	bool operator>(const dateObj& rVal) const;
	bool operator==(const dateObj& rVal) const;
};

YAML::Emitter& operator << (YAML::Emitter& emitter, const dateObj& date);
void operator >> (const YAML::Node& node, dateObj* date);

#endif /* DATEOBJ_H_ */
