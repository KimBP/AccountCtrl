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
	Post* post = 0;
	int discrepancy = 0;

	addAndMakeVisible(groupTransaction_ = new GroupComponent("GroupComponent-transaction","Transaction Data") );

	addAndMakeVisible(groupReal_ = new GroupComponent("GroupComponent-real","Real Accounts") );

	while ((post = SingletonDataBase::Instance().FindPost(DataBase::RealAccount, transId, post)) != NULL)
	{
		realPostViews_.add(new PostView(post));
		realPosts_.add(post);
		addAndMakeVisible(realPostViews_.getLast());
		discrepancy += post->getValue();
	}

	addAndMakeVisible(groupVirt_ = new GroupComponent("GroupComponent-virt","Virtual Accounts") );

	post = 0;
	while ((post = SingletonDataBase::Instance().FindPost(DataBase::VirtualAccount, transId, post)) != NULL)
	{
		virtPostViews_.add(new PostView(post));
		virtPosts_.add(post);
		addAndMakeVisible(virtPostViews_.getLast());
		discrepancy -= post->getValue();
	}

	addAndMakeVisible(labelDiscrepancy_ = new Label("Discrepancy", " Discrepancy: " + Valeur(discrepancy).asString()) );
	// Buttons:
	// - Delete
	// - Next/Prev
	// - Cancel

	addAndMakeVisible(buttonDelete_ = new TextButton(TRANS("Delete"),"buttonDelete_"));
	buttonDelete_->addListener(this);

	addAndMakeVisible(buttonCancel_ = new TextButton(TRANS("Cancel"),"buttonCancel_"));
	buttonCancel_->addListener(this);

	DBG("size: realpostViews=" + String(realPostViews_.size()) + " virtPostViews=" + String(virtPostViews_.size()));

	setBounds(0,0,500, ( 1 + realPostViews_.size()+virtPostViews_.size() ) * buttonHeight + (groupCnt+1) * boundary);
	//centreWithSize(1000,400);
	setVisible(true);
	setAlwaysOnTop(true);
}

TransactionView::~TransactionView() {
	realPostViews_.clear(true);
	virtPostViews_.clear(true);
	realPosts_.clear(false);
	virtPosts_.clear(false);
	deleteAndZero(groupReal_);
	deleteAndZero(groupVirt_);
	deleteAndZero(groupTransaction_);
	deleteAndZero(labelDiscrepancy_);
	deleteAndZero(buttonDelete_);
	deleteAndZero(buttonCancel_);
}


// ==============================================================
// ButtonListener
void TransactionView::buttonClicked (Button* buttonThatWasClicked)
{
	if (buttonDelete_ == buttonThatWasClicked)
	{
		while ( realPosts_.size()) {
			Post* post = realPosts_.removeAndReturn(0);
			post->getAccount().delPost(post);
		}
		while ( virtPosts_.size()) {
			Post* post = virtPosts_.removeAndReturn(0);
			post->getAccount().delPost(post);
		}
	}
	if (buttonCancel_ == buttonThatWasClicked)
	{
		/* Do nothing - but exit modal state */
	}


	DialogWindow* dw = findParentComponentOfClass<DialogWindow>();

	if (dw != 0)
	{
		dw->exitModalState (1234);
	}

}

void TransactionView::resized()
{

	DBG("Winsize: y: "+ String(getHeight() ) ) ;

	int groupTransHeight = boundary + buttonHeight;
	int yPos = boundary;
	DBG("groupTransaction y:"+String(yPos) +" h: " + String(groupTransHeight));
	groupTransaction_->setBounds(0,yPos,getWidth(), groupTransHeight);
	yPos += boundary;

	labelDiscrepancy_->setBounds(0,yPos, getWidth(), buttonHeight);
	yPos += buttonHeight;

	int groupRealHeight = realPostViews_.size()*buttonHeight + boundary;
	yPos = boundary*2 + groupTransHeight;
	DBG("groupReal y:"+String(yPos) + " h: "+ String(groupRealHeight));
	groupReal_->setBounds(0,yPos, getWidth(), groupRealHeight);
	yPos += boundary;
	for(int i=0; i < realPostViews_.size(); i++)
	{
		DBG("Post Real: y: "+String(yPos));
		realPostViews_[i]->setBounds(0, yPos, getWidth(), buttonHeight );
		yPos += buttonHeight;
	}

	int groupVirtHeight = getHeight()-(groupCnt+1)*boundary-groupTransHeight-groupRealHeight;
	yPos = boundary*3 + groupTransHeight + groupRealHeight;
	DBG("groupVirt y:"+String(yPos) + " h: "+ String(groupVirtHeight));
	groupVirt_->setBounds(0,yPos, getWidth(), groupVirtHeight);
	yPos += boundary;
	for(int i=0; i < virtPostViews_.size(); i++)
	{
		DBG("Post Virt: y: "+String(yPos));
		virtPostViews_[i]->setBounds(0, yPos, getWidth(), buttonHeight );
		yPos += buttonHeight;
	}
}
