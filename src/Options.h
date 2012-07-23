/*
 * Options.h
 *
 *  Created on: 04/12/2010
 *      Author: kbp
 *
 *  The options database is created as a simple singleton
 */

#ifndef OPTIONS_H_
#define OPTIONS_H_

#include "includes.h"

class Options
{
public:
	void languageSet(const String lang);
	const String& dataFileGet() const;
	void widthSet(int width);
	void heightSet(int height);
	int widthGet() const;
	int heightGet() const;
	void listWidthSet(int width);
	void listHeightSet(int height);
	int  listWidthGet() const;
	int  listHeightGet() const;
	bool isDataChanged() const;
	void markNotChanged();
	Colour colourGet() const;
	bool save(int version = 0);
	bool load();

	static Options& Instance();

private:
	String translationFileName_;
	String dataFileName_;
	int  width_;
	int  height_;
	bool optionsChanged_;
	Colour colour_;
	int  listWidth_;
	int  listHeight_;

    // Singleton data
    static Options* pInstance;

    // Private constructors etc to avoid external creation and copying
	Options();
	virtual ~Options();
	Options(const Options&);
	Options& operator=(const Options&);
	static const String resourseFileName;

};



#endif /* OPTIONS_H_ */
