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

Options::Options()
: dataFileName_(String::empty)
  , width_(1200)
  , height_(800)
  , listWidth_(500)
  , listHeight_(700)
  , translationFileName_(String::empty)
  , optionsChanged_(false)
  , colour_(Colour (0xffc1d0ff))
{
	const bool migrate = ! optionsFile().existsAsFile() && legacyOptionsFile().existsAsFile();
	load();
	if (migrate)
	{
		save(); // Copy old settings to the new location
	}
	if (dataFileName_.isEmpty())
	{
		DBG("Hard coding data file to data.yml");
		dataFileName_ = "data.yml";
	}

	if (translationFileName_.isNotEmpty())
	{
		File translation(translationFileName_);
		LocalisedStrings* locals = new LocalisedStrings(translation, true);
		LocalisedStrings::setCurrentMappings(locals);
	}
}

Options::~Options() {
	if (optionsChanged_)
	{
		save();
	}
}

void Options::languageSet(const String lang)
{

	optionsChanged_ = true;
}
const String& Options::dataFileGet() const {return dataFileName_;}
void Options::widthSet(int width) {
	if (width_ != width)
	{
		width_ = width;
		optionsChanged_ = true;
	}
}
void Options::heightSet(int height) {
	if (height_ != height)
	{
		height_ = height;
		optionsChanged_ = true;
	}
}
int Options::widthGet() const {return width_;}
int Options::heightGet() const {return height_;}

int Options::listWidthGet() const {return listWidth_;};
int Options::listHeightGet() const {return listHeight_;};
void Options::listWidthSet(int width) {
	if (listWidth_ != width)
	{
		listWidth_ = width;
		optionsChanged_ = true;
	}
}
void Options::listHeightSet(int height) {
	if (listHeight_ != height)
	{
		listHeight_ = height;
		optionsChanged_ = true;
	}
}

bool Options::isDataChanged() const { return optionsChanged_;}
Colour Options::colourGet() const {return colour_;}

void Options::markNotChanged() {optionsChanged_ = false;}
bool Options::load()
{
	File file = optionsFile();
	if (! file.existsAsFile())
	{
		file = legacyOptionsFile();
		if (! file.existsAsFile())
			return false;
	}
	std::ifstream fin(file.getFullPathName().toUTF8()) ;

    YAML::Parser parser(fin);
    YAML::Node doc;
    parser.GetNextDocument(doc);

    for(int i = 0; i < doc.size(); i++)
    {
    	if (doc[i].FindValue("Colour"))
    	{
    	}
		if (doc[i].FindValue("Height"))
		{
			doc[i]["Height"] >> height_;
			//std::cout << "Read Height: " << height_ << std::endl;
		}
		if (doc[i].FindValue("Width"))
		{
			doc[i]["Width"] >> width_;
			//std::cout << "Read Width: " << width_ << std::endl;
		}
		if (doc[i].FindValue("ListHeight"))
		{
			doc[i]["ListHeight"] >> listHeight_;
			//std::cout << "Read ListHeight: " << listHeight_ << std::endl;
		}
		if (doc[i].FindValue("ListWidth"))
		{
			doc[i]["ListWidth"] >> listWidth_;
			//std::cout << "Read ListWidth: " << listWidth_ << std::endl;
		}
		if (doc[i].FindValue("DataFile"))
		{
			std::string name;
			doc[i]["DataFile"] >> name;
			dataFileName_ = String::fromUTF8(name.c_str());

		}
		if (doc[i].FindValue("Language"))
		{
			std::string name;
			doc[i]["Language"] >> name;
			translationFileName_ = String::fromUTF8(name.c_str());
		}
    }
	return true;
}

bool Options::save(int version)
{
	YAML::Emitter out;

	out << YAML::BeginSeq;
	out << YAML::BeginMap;
	out << YAML::Key << "Colour";
	out << YAML::Value << colour_.toString().toUTF8();
	out << YAML::Key << "Width";
	out << YAML::Value << width_;
	out << YAML::Key << "Height";
	out << YAML::Value << height_;
	out << YAML::Key << "ListWidth";
	out << YAML::Value << listWidth_;
	out << YAML::Key << "ListHeight";
	out << YAML::Value << listHeight_;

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
	out << YAML::EndMap;
	out << YAML::EndSeq;

	const File file = optionsFile();
	if (file.getParentDirectory().createDirectory().failed())
		return false;
	std::ofstream fout(file.getFullPathName().toUTF8()) ;
	fout << out.c_str()  << std::endl;
	fout.close();
	if (! fout)
		return false;
	optionsChanged_ = false;

	return true;

}

/*
 *  Static data
 */
File Options::optionsFile()
{
	File configDir;
	const String xdg = SystemStats::getEnvironmentVariable("XDG_CONFIG_HOME", String::empty);
	if (File::isAbsolutePath(xdg))
		configDir = File(xdg);
	else
		configDir = File("~/.config");
	return configDir.getChildFile("AccountCtrl").getChildFile("accCtrl.res");
}

File Options::legacyOptionsFile()
{
	return File::getCurrentWorkingDirectory().getChildFile("res/.accCtrl.res");
}

/*
Options& Options::Instance()
{
	if (!pInstance)
	{
		pInstance = new Options;
		pInstance->load();
	}
	return *pInstance;
}

Options* Options::pInstance = 0;
*/
