/*
 * Options.h
 *
 *  Created on: 04/12/2010
 *      Author: kbp
 */

#ifndef OPTIONS_H_
#define OPTIONS_H_

#include "includes.h"

class Options
{
public:
	Options(String dataFileName = String::empty);
	virtual ~Options();
	void languageSet(const String lang);
	const String& dataFileGet() const;
	void widthSet(int width);
	void heightSet(int height);
	int widthGet() const;
	int heightGet() const;
	bool isDataChanged() const;
	void markNotChanged();
	Colour colourGet() const;
	bool save(int version = 0);
	bool load();

private:
	String translationFileName_;
	String dataFileName_;
	int  width_;
	int  height_;
	bool optionsChanged_;
	Colour colour_;


	static const String resourseFileName;
};



#endif /* OPTIONS_H_ */
