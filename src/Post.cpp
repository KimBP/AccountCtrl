/*
 * Post.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Post.h"

Post::~Post() {
	// TODO Auto-generated destructor stub
}

Post::Post(double val, String desc, String user, bool checked)
: checked(checked) {
	description = desc;
	this->user = user;
	value = val;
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

YAML::Emitter& operator << (YAML::Emitter& emitter, const Post& post)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key << "User" << YAML::Value << post.getUser().toUTF8();
	emitter << YAML::Key << "Text" << YAML::Value << post.getDesc().toUTF8();
	emitter << YAML::Key << "Value" << YAML::Value << String(post.getValue(),2).toUTF8();
	emitter << YAML::EndMap;

	return emitter;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key << "User" << YAML::Value << post->getUser().toUTF8();
	emitter << YAML::Key << "Text" << YAML::Value << post->getDesc().toUTF8();
	emitter << YAML::Key << "Value" << YAML::Value << String(post->getValue(),2).toUTF8();
	emitter << YAML::EndMap;

	return emitter;
}
