/*
 * Post.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Post.h"

Post::Post()
: checked(false)
  ,description(0)
  ,user(0)
  ,value(0)
{

}

Post::~Post() {
	// TODO Auto-generated destructor stub
}

Post::Post(double val, String desc, String user, bool checked)
: checked(checked)
, value(val)
, user(user)
, description(desc)
{
}

void Post::check(){
	checked=true;
};
const bool Post::isChecked() const
{
	return checked;
};
const double Post::getValue() const
{
	return value;
};

const String Post::getDesc() const
{
	return description;
}

const String Post::getUser() const
{
	return user;
}

void Post::setValue(double val)
{
	value = val;
}
void Post::setDesc(String desc)
{
	description = desc;
}
void Post::setUser(String user)
{
	this->user = user;
}
/*
YAML::Emitter& operator << (YAML::Emitter& emitter, const Post& post)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key << "User" << YAML::Value << post.getUser().toUTF8();
	emitter << YAML::Key << "Text" << YAML::Value << post.getDesc().toUTF8();
	emitter << YAML::Key << "Value" << YAML::Value << String(post.getValue(),2).toUTF8();
	emitter << YAML::EndMap;

	return emitter;
}
*/
YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key << "User" << YAML::Value << post->getUser().toUTF8();
	emitter << YAML::Key << "Text" << YAML::Value << post->getDesc().toUTF8();
	emitter << YAML::Key << "Value" << YAML::Value << String(post->getValue(),2).toUTF8();
	emitter << YAML::EndMap;
	return emitter;
}

void operator >> (const YAML::Node& node, Post* post)
{
	if (node.FindValue("User"))
	{
		std::string user;
		node["User"]>>user;
		post->setUser(user.c_str());
	}
	if (node.FindValue("Text"))
	{
		std::string text;
		node["Text"]>>text;
		post->setDesc(text.c_str());

	}
	if (node.FindValue("Value"))
	{
		double value;
		node["Value"]>>value;
		post->setValue(value);
	}

}
