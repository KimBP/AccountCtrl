/*
 * Options.h
 *
 *  Created on: 04/12/2010
 *      Author: kbp
 *
 *  The options database is created for use as a singleton
 *  utilising SingletonHolder
 *  Refer the singleton with the define
 *  SingletonHolder<Options>.Instance()
 */

#ifndef OPTIONS_H_
#define OPTIONS_H_

#include "includes.h"
#include "SingletonHolder.h"

class Options
{
	friend class SingletonHolder<Options,EmptyType>;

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

private:
	String translationFileName_;
	String dataFileName_;
	int  width_;
	int  height_;
	bool optionsChanged_;
	Colour colour_;
	int  listWidth_;
	int  listHeight_;

    // Private constructors etc to avoid external creation and copying
	Options(void);
	virtual ~Options();

	Options(const Options&);
	Options& operator=(const Options&);
	// ~/.config/AccountCtrl/accCtrl.res (or $XDG_CONFIG_HOME/AccountCtrl/...)
	static File optionsFile();
	// Where older versions kept it, relative to the working directory.
	// Only read, and only if optionsFile() does not exist yet.
	static File legacyOptionsFile();

	// Demand from SingletonHolder
	static Options* Create() {
		return new Options;
	}

	static	void Destroy(Options *inst) {
		delete inst;
	}
};


#define SingletonOptions SingletonHolder<Options, EmptyType>

#endif /* OPTIONS_H_ */
