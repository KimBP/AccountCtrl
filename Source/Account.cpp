/*
 * Account.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */
#include "Account.h"

Account::Account(bool readDouble = false)
: name(0)
  , startVal(0)
  , endVal(0)
  , polluted_(0)
  , readDouble(readDouble)
{
	for(int i=0; i< maxBudgetIdx; i++)
	{
		budget_[i] = 0;
	}
}

Account::Account(String name, int startVal)
: name(name)
  , startVal(startVal)
  , endVal(startVal)
  , polluted_(0)
{
	for(int i=0; i< maxBudgetIdx; i++)
	{
		budget_[i] = 0;
	}
}

Account::~Account() {
}

void Account::addPost(Post *post) {
	postArr.add(post);
	post->setAccount(this);
	endVal += post->getValue();
	polluted_ = true;
}

Post* Account::releasePost(Post *post)
{
	if (! postArr.contains(post))
	{
		return 0;
	}
	postArr.removeObject(post, false);
	endVal -= post->getValue();
	post->setAccount(0);
	polluted_ = true;
	return post;
}

void Account::deletePost(Post *post)
{
	delete releasePost(post);
}

void Account::setPostValue(Post *post, int val)
{
	jassert(postArr.contains(post));
	endVal += val - post->getValue();
	post->setValue(val);
	polluted_ = true;
}

void Account::checkPost(Post *post) {
	post->check();
	polluted_ = true;
}

const Post* Account::FindPost(int transId, const Post* prevPost) const
{
	// Active posts first, then removed ones, as one sequence
	const int total = postArr.size() + removedArr.size();
	int i = 0;
	if (prevPost)
	{ // First find index for prevPost
		for (i = 0; i < total; i++)
		{
			const Post* post = (i < postArr.size() ? postArr[i] : removedArr[i - postArr.size()]);
			if (post == prevPost)
			{
				i++;
				break;
			}
		}
	}
	for (; i < total; i++)
	{
		const Post* post = (i < postArr.size() ? postArr[i] : removedArr[i - postArr.size()]);
		if (post->getTransId() == transId)
		{
			return post;
		}
	}
	return 0;
}

const int Account::endValGet() const
{
	return endVal;
}
const int Account::startValGet() const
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
void Account::startValSet(int startVal)
{
	endVal -= this->startVal;
	endVal += startVal;
	this->startVal = startVal;
	polluted_ = true;
}

void Account::checkAll()
{
	for (int i = 0; i < postArr.size(); i++)
	{
		postArr[i]->check(true);
	}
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
			postArr.remove(idx, false);   // keep it as transaction history
			post->setRemoved(true);
			removedArr.add(post);
			polluted_ = true;
		}
		else
		{ // next
			idx++;
		}
		post = postArr[idx];
	}
}

int Account::removedSize() const
{
	return removedArr.size();
}

Post* Account::removedGet(int index) const
{
	return removedArr[index];
}

void Account::addRemovedPost(Post *post)
{
	// Unlike addPost(): the value is already part of startVal
	removedArr.add(post);
	post->setAccount(this);
	post->setRemoved(true);
}

void Account::purgeRemoved(const SortedSet<unsigned int>& activeTransIds)
{
	for (int i = removedArr.size() - 1; i >= 0; i--)
	{
		const unsigned int transId = removedArr[i]->getTransId();
		if (transId == 0 || ! activeTransIds.contains(transId))
		{
			removedArr.remove(i);   // deletes the post
		}
	}
}

int Account::getBudget(int idx) const
{
	if (idx < maxBudgetIdx)
	{
		return budget_[idx];
	}
	else
	{
		return 0;
	}
}

void Account::setBudget(int idx, int val)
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
	if (acc->removedSize() > 0)
	{
		emitter << YAML::Key << "Removed";
		emitter << YAML::Value;
		emitter << YAML::BeginSeq;
			for (int post = 0; post < acc->removedSize(); post++)
			{
				emitter << acc->removedGet(post);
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
	int startVal;
	if (acc->readDouble)
	{
		double doubleStartVal;
		node["StartVal"] >> doubleStartVal;
		startVal = 100*doubleStartVal;
	}
	else
	{
		node["StartVal"] >>startVal;
	}

	node["Name"] >> name;
	String juceName = String::fromUTF8(name.c_str());
	acc->nameSet(juceName);
	acc->startValSet(startVal);
	if (node.FindValue("Budget"))
	{
		for (int i=0; i< Account::maxBudgetIdx; i++)
		{
			if (acc->readDouble)
			{
				double val = node["Budget"][i];
				val *= 100;
				acc->setBudget(i, val);
			}
			else
			{
				acc->setBudget(i, node["Budget"][i]);
			}
		}
	}
	if (node.FindValue("Posts"))
	{
		const YAML::Node& postNodes = node["Posts"];
		for(unsigned int i=0; i < postNodes.size();i++)
		{
			Post *post = new Post(acc->readDouble);
			postNodes[i] >> post;
			acc->addPost(post);
		}
	}
	// Since file version 0.51. Older files simply don't have it.
	if (node.FindValue("Removed"))
	{
		const YAML::Node& postNodes = node["Removed"];
		for(unsigned int i=0; i < postNodes.size();i++)
		{
			Post *post = new Post(acc->readDouble);
			postNodes[i] >> post;
			acc->addRemovedPost(post);
		}
	}
	acc->unpollute();
}


