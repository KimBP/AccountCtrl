/*
 * Post.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Post.h"

Post::Post(bool readDouble)
: checked(false)
  ,description(0)
  ,user(0)
  ,value(0)
  ,readDouble(readDouble)
  ,transId(0)
  ,removed_(false)
  ,acc(0)
{

}

Post::~Post() {

}

Post::Post(int val, String desc, unsigned int transId, String user, bool checked)
: checked(checked)
, value(val)
, user(user)
, description(desc)
, transId(transId)
, removed_(false)
, acc(0)
{
}

Account& Post::getAccount() const
{
	return *this->acc;
}

void Post::setAccount(Account* acc)
{
	this->acc = acc;
}

void Post::check(bool check){
	checked=check;
};
const bool Post::isChecked() const
{
	return checked;
};

const int Post::getValue() const
{
	return value;
}

const String Post::getDesc() const
{
	return description;
}

const String Post::getUser() const
{
	return user;
}

const dateObj& Post::getDate() const
{
	return date;
}

const unsigned int Post::getTransId() const
{
	return transId;
}

// Only used for conversion from before V0.42
void Post::setValue(double val)
{
	value = val * 100;
}
void Post::setValue(int val)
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
void Post::setDate(dateObj& date)
{
	this->date = date;
}
void Post::setTransId(unsigned int transId)
{
	this->transId = transId;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, const Post* post)
{
	emitter << YAML::BeginMap;
		emitter << YAML::Key << "User" << YAML::Value << post->getUser().toUTF8();
		emitter << YAML::Key << "Text" << YAML::Value << post->getDesc().toUTF8();
		emitter << YAML::Key << "Value" << YAML::Value << post->getValue();
		//emitter << YAML::Key << "Value" << YAML::Value << String(post->getIntValue()).toUTF8();
		emitter << YAML::Key << "Date" << YAML::Value << post->getDate();
		emitter << YAML::Key << "Checked" << YAML::Value << (post->isChecked() ? 1 : 0);
		emitter << YAML::Key << "TransactionId" << YAML::Value << post->getTransId();
	emitter << YAML::EndMap;
	return emitter;
}

void operator >> (const YAML::Node& node, Post* post)
{
	if (node.FindValue("User"))
	{
		std::string user;
		node["User"]>>user;
		String juceUser = String::fromUTF8(user.c_str());
		post->setUser(juceUser);
	}
	if (node.FindValue("Text"))
	{
		std::string text;
		node["Text"]>>text;
		String juceText = String::fromUTF8(text.c_str());
		post->setDesc(juceText);

	}
	if (node.FindValue("Value"))
	{
		if (post->readDouble)
		{
			double value;
			node["Value"]>>value;
			post->setValue(value);
		}
		else
		{
			int value;
			node["Value"]>>value;
			post->setValue(value);
		}
	}
	if (node.FindValue("Date"))
	{
		dateObj date;
		node["Date"] >> &date;
		post->setDate(date);
	}
	if (node.FindValue("Checked"))
	{
		int checked;
		node["Checked"] >> checked;
		post->check(checked==1 ? true : false);
	}
	if (node.FindValue("TransactionId"))
	{
		unsigned int transId;
		node["TransactionId"] >> transId;
		post->setTransId(transId);
	}
}
