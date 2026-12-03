/*
 * transactionView.cpp
 *
 *  Created on: Jul 17, 2012
 *      Author: kbp
 */

#include "TransactionView.h"
#include "DataBase.h"
#include "Valeur.h"

TransactionView::TransactionView(int transId)
: transactionId_(transId)
, groupReal_(0)
, groupVirt_(0)
{
	const Post* post = 0;
	int discrepancy = 0;

	addAndMakeVisible(groupTransaction_ = new GroupComponent("GroupComponent-transaction","Transaction Data") );

	// Editor
	//	addAndMakeVisible(labelEditor_ = new Label(T("Editor"), xx) );
	// Editor date
	// Transaction date
	// Discrepancy

	addAndMakeVisible(groupReal_ = new GroupComponent("GroupComponent-real","Real Accounts") );

	while (post = SingletonDataBase::Instance().FindPost(DataBase::RealAccount, transId, post))
	{
		realPost_.add(new PostView(post));
		addAndMakeVisible(realPost_.getLast());
		discrepancy += post->getValue();
	}

	addAndMakeVisible(groupVirt_ = new GroupComponent("GroupComponent-virt","Virtual Accounts") );

	post = 0;
	while (post = SingletonDataBase::Instance().FindPost(DataBase::VirtualAccount, transId, post))
	{
		virtPost_.add(new PostView(post));
		addAndMakeVisible(virtPost_.getLast());
		discrepancy -= post->getValue();
	}

	addAndMakeVisible(labelDiscrepancy_ = new Label("Discrepancy", "Discrepancy: " + Valeur(discrepancy).asString()) );
	// Buttons:
	// - Delete
	// - Next/Prev
	// - Cancel

	setBounds(0,0,500, layout(false));
	//centreWithSize(1000,400);
	setVisible(true);
	setAlwaysOnTop(true);
}

TransactionView::~TransactionView() {
	realPost_.clear(true);
	virtPost_.clear(true);
	deleteAndZero(groupReal_);
	deleteAndZero(groupVirt_);
	deleteAndZero(groupTransaction_);
	deleteAndZero(labelDiscrepancy_);
}

#if 0
void TransactionView::buttonClicked (Button* buttonThatWasClicked)
{

	if (addButton == buttonThatWasClicked)
	{
		if (realPost->getVal() != virtPost->getVal())
		{


		}
		dateObj& date = dateComp->getDate();
		unsigned int transId = db->nextTransactionId();
		realPost->doPost(date, transId);
		virtPost->doPost(date, transId);
		firstTimeRealValChanged = true;
	}
}
#endif

void TransactionView::resized()
{
	layout(true);
}

int TransactionView::layout(bool apply)
{
	const int width = getWidth();
	int yPos = boundary;

	// Each group: a title strip (boundary), its rows, and padding at the bottom
	// (boundary) so the last row clears the group's frame.

	// Transaction data: the discrepancy line
	const int groupTransHeight = boundary + buttonHeight + boundary;
	if (apply)
	{
		groupTransaction_->setBounds(0, yPos, width, groupTransHeight);
		labelDiscrepancy_->setBounds(0, yPos + boundary, width, buttonHeight);
	}
	yPos += groupTransHeight + boundary;

	// Real and virtual posts
	GroupComponent* groups[] = { groupReal_, groupVirt_ };
	OwnedArray<PostView>* posts[] = { &realPost_, &virtPost_ };
	for (int g = 0; g < 2; g++)
	{
		const int groupHeight = boundary + posts[g]->size() * buttonHeight + boundary;
		if (apply)
		{
			groups[g]->setBounds(0, yPos, width, groupHeight);
			for (int i = 0; i < posts[g]->size(); i++)
			{
				(*posts[g])[i]->setBounds(0, yPos + boundary + i * buttonHeight, width, buttonHeight);
			}
		}
		yPos += groupHeight + boundary;
	}

	return yPos;
}
