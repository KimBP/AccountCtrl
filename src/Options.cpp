/*
 * Options.cpp
 *
 *  Created on: 04/12/2010
 *      Author: kbp
 */

#include "yaml.h"
#include <iostream>
#include <fstream>

#include "Options.h"

Options::Options(String dataFileName)
: dataFileName_(dataFileName)
  , width_(1200)
  , height_(800)
  , translationFileName_(String::empty)
  , optionsChanged_(false)
  , colour_(Colour (0xffc1d0ff))
{
	DBG("In options construct");
	// TODO Load resourse file here
	dataFileName_ = T("data.yml");

	if (translationFileName_.isNotEmpty())
	{
		File translation(translationFileName_);
		LocalisedStrings* locals = new LocalisedStrings(translation);
		LocalisedStrings::setCurrentMappings(locals);
	}
	DBG("Leaving options construct");
}

Options::~Options() {
}

void Options::languageSet(const String lang)
{

	optionsChanged_ = true;
}
const String& Options::dataFileGet() const {return dataFileName_;}
void Options::widthSet(int width) {
	width_ = width;
	optionsChanged_ = true;
}
void Options::heightSet(int height) {
	height_ = height;
	optionsChanged_ = true;
}
int Options::widthGet() const {return width_;}
int Options::heightGet() const {return height_;}

bool Options::isDataChanged() const { return optionsChanged_;}
Colour Options::colourGet() const {return colour_;}

bool Options::save(int version)
{
	YAML::Emitter out;

	out << YAML::BeginMap;
	out << YAML::Key << "Colour";
	out << YAML::Value << colour_.toString().toUTF8();
	out << YAML::Key << "Width";
	out << YAML::Value << width_;
	out << YAML::Key << "Height";
	out << YAML::Value << height_;
	if (dataFileName_.isNotEmpty())
	{
		out << YAML::Key <<  "DataFile";
		out << YAML::Value << dataFileName_.toUTF8();
	}
	if (translationFileName_.isNotEmpty())
	{
		out << YAML::Key << "Language";
		out << YAML::Value << translationFileName_.toUTF8();
	}
	String txx(CharPointer_UTF8 ("Bøndergaard"));
	out << YAML::Key << "Test";
	out << YAML::Value << txx.toUTF8();
	out << YAML::EndMap;

    // Output emitter to file (and std out)
	std::cout << out.c_str() << std::endl;
	std::ofstream fout(resourseFileName.toUTF8()) ;
	fout << out.c_str()  << std::endl;
	fout.close();
	optionsChanged_ = false;

	return true;

}

const String Options::resourseFileName = String ("res/.accCtrl.res");
