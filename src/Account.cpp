/*
 * Account.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "Account.h"

Account::Account()
: name(0)
  , startVal(0)
  , endVal(0)
  , polluted_(0)
{
	for(int i=0; i< maxBudgetIdx; i++)
	{
		budget_[i] = 0.0;
	}
}

Account::Account(String name, double startVal)
: name(name)
  , startVal(startVal)
  , endVal(startVal)
  , polluted_(0)
{
	for(int i=0; i< maxBudgetIdx; i++)
	{
		budget_[i] = 0.0;
	}
}

Account::~Account() {
}

void Account::addPost(Post *post) {
	postArr.add(post);
	endVal += post->getValue();
	polluted_ = true;
}


void Account::checkPost(Post *post) {
	post->check();
	polluted_ = true;
}

const double Account::endValGet() const
{
	return endVal;
}
const double Account::startValGet() const
{
	return startVal;
}

const String Account::nameGet() const {
	return name;
}

const int Account::size() const {
	return postArr.size();
}


Post *Account::postGet(int index) const
{
	return postArr[index];
}

void Account::nameSet(String name)
{
	this->name = name;
	polluted_=true;
}
void Account::startValSet(double startVal)
{
	endVal -= this->startVal;
	endVal += startVal;
	this->startVal = startVal;
	polluted_ = true;
}

void Account::removeChecked()
{
	int idx=0;
	Post *post = postArr[idx];
	while (post)
	{
		if (post->isChecked())
		{
			startVal += post->getValue();
			postArr.remove(idx);
		}
		else
		{ // next
			idx++;
		}
		post = postArr[idx];
	}
}

double Account::getBudget(int idx) const
{
	if (idx < maxBudgetIdx)
	{
		return budget_[idx];
	}
	else
	{
		return 0.0;
	}
}

void Account::setBudget(int idx, double val)
{
	if (idx < maxBudgetIdx)
	{
		budget_[idx] = val;
		polluted_ = true;
	}
}

bool Account::isPolluted() const
{
  return polluted_;
}

void Account::pollute()
{
	polluted_ = true;
}

void Account::unpollute()
{
	polluted_ = false;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, Account& acc)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key <<  "Name";
	emitter << YAML::Value << acc.nameGet().toUTF8();
	emitter << YAML::Key << "StartVal";
	emitter << YAML::Value << acc.startValGet();
	if (acc.size() > 0)
	{
		emitter << YAML::Key << "Posts";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc.size(); post++)
			{
				emitter << acc.postGet(post);
			}
			emitter << YAML::EndSeq;
	}
	emitter << YAML::EndMap;
	acc.unpollute();

	return emitter;
}

YAML::Emitter& operator << (YAML::Emitter& emitter, Account* acc)
{
	emitter << YAML::BeginMap;
	emitter << YAML::Key <<  "Name";
	emitter << YAML::Value << acc->nameGet().toUTF8();
	emitter << YAML::Key << "StartVal";
	emitter << YAML::Value << acc->startValGet();
	emitter << YAML::Key << "Budget";
	emitter << YAML::Value ;
		emitter << YAML::Flow;
		emitter << YAML::BeginSeq;
			for(int i = 0; i < Account::maxBudgetIdx; i++)
			{
				emitter << acc->getBudget(i);
			}
		emitter << YAML::EndSeq;

	if (acc->size() > 0)
	{
		emitter << YAML::Key << "Posts";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc->size(); post++)
			{
				emitter << acc->postGet(post);
			}
		emitter << YAML::EndSeq;
	}
	emitter << YAML::EndMap;
	acc->unpollute();
	return emitter;
}

void operator >> (const YAML::Node& node, Account* acc)
{
	std::string name;
	double startVal;

	node["Name"] >> name;
	node["StartVal"] >>startVal;
	String juceName = String::fromUTF8(name.c_str());
	acc->nameSet(juceName);
	acc->startValSet(startVal);
	if (node.FindValue("Budget"))
	{
		for (int i=0; i< Account::maxBudgetIdx; i++)
		{
			acc->setBudget(i, node["Budget"][i]);
		}
	}
	if (node.FindValue("Posts"))
	{
		const YAML::Node& postNodes = node["Posts"];
		for(unsigned int i=0; i < postNodes.size();i++)
		{
			Post *post = new Post();
			postNodes[i] >> post;
			acc->addPost(post);
		}
	}
	acc->unpollute();
}


