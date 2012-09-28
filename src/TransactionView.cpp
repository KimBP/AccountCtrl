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

	addAndMakeVisible(groupTransaction_ = new GroupComponent(T("GroupComponent-transaction"),T("Transaction Data")) );

	// Editor
	//	addAndMakeVisible(labelEditor_ = new Label(T("Editor"), xx) );
	// Editor date
	// Transaction date
	// Discrepancy

	addAndMakeVisible(groupReal_ = new GroupComponent(T("GroupComponent-real"),T("Real Accounts")) );

	while (post = SingletonDataBase::Instance().FindPost(DataBase::RealAccount, transId, post))
	{
		realPost_.add(new PostView(post));
		addAndMakeVisible(realPost_.getLast());
		discrepancy += post->getValue();
	}

	addAndMakeVisible(groupVirt_ = new GroupComponent(T("GroupComponent-virt"),T("Virtual Accounts")) );

	post = 0;
	while (post = SingletonDataBase::Instance().FindPost(DataBase::VirtualAccount, transId, post))
	{
		virtPost_.add(new PostView(post));
		addAndMakeVisible(virtPost_.getLast());
		discrepancy -= post->getValue();
	}

	addAndMakeVisible(labelDiscrepancy_ = new Label(T("Discrepancy"), T("Discrepancy: " + Valeur(discrepancy).asString()) ));
	// Buttons:
	// - Delete
	// - Next/Prev
	// - Cancel

	setBounds(0,0,500, ( 1 + realPost_.size()+virtPost_.size() ) * buttonHeight + (groupCnt+1) * boundary);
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

	DBG(T("Winsize: y: "+ String(getHeight() ) ) );

	int groupTransHeight = boundary + buttonHeight;
	int yPos = boundary;
	DBG(T("groupTransaction y:"+String(yPos) +" h: " + String(groupTransHeight)));
	groupTransaction_->setBounds(0,yPos,getWidth(), groupTransHeight);
	yPos += boundary;

	labelDiscrepancy_->setBounds(0,yPos, getWidth(), buttonHeight);
	yPos += buttonHeight;

	int groupRealHeight = realPost_.size()*buttonHeight + boundary;
	yPos = boundary*2 + groupTransHeight;
	DBG(T("groupReal y:"+String(yPos) + " h: "+ String(groupRealHeight)));
	groupReal_->setBounds(0,yPos, getWidth(), groupRealHeight);
	yPos += boundary;
	for(int i=0; i < realPost_.size(); i++)
	{
		DBG(T("Post Real: y: "+String(yPos)));
		realPost_[i]->setBounds(0, yPos, getWidth(), buttonHeight );
		yPos += buttonHeight;
	}

	int groupVirtHeight = getHeight()-(groupCnt+1)*boundary-groupTransHeight-groupRealHeight;
	yPos = boundary*3 + groupTransHeight + groupRealHeight;
	DBG(T("groupVirt y:"+String(yPos) + " h: "+ String(groupVirtHeight)));
	groupVirt_->setBounds(0,yPos, getWidth(), groupVirtHeight);
	yPos += boundary;
	for(int i=0; i < virtPost_.size(); i++)
	{
		DBG(T("Post Virt: y: "+String(yPos)));
		virtPost_[i]->setBounds(0, yPos, getWidth(), buttonHeight );
		yPos += buttonHeight;
	}

}
