/*
 * PostView.cpp
 *
 *  Created on: Jul 23, 2012
 *      Author: kbp
 */

#include "PostView.h"
#include "Valeur.h"

PostView::PostView(Post const *  post)
: post_(post)
, labelAccount_(0)
, labelUser_(0)
, labelDesc_(0)
, labelValue_(0)
{
	addAndMakeVisible(labelAccount_ = new Label("Name", post_->getAccount().nameGet()) );
	addAndMakeVisible(labelUser_ = new Label("User", post_->getUser() ) );
	addAndMakeVisible(labelDesc_ = new Label("Desc", post_->getDesc() ) );
	addAndMakeVisible(labelValue_ = new Label("Value", Valeur(post->getValue() ).asString()));

	if (post_->getAccount().isClosed())
	{
		labelAccount_->setText(post_->getAccount().nameGet() + " " + TRANS("(closed)"), dontSendNotification);
	}
	if (post_->isRemoved())
	{
		// Removed by 'Remove checked': shown as history only
		labelDesc_->setText(post_->getDesc() + " " + TRANS("(removed)"), dontSendNotification);
		Label* labels[] = { labelAccount_, labelUser_, labelDesc_, labelValue_ };
		for (Label* label : labels)
		{
			label->setColour(Label::textColourId, Colours::grey);
		}
	}
}

PostView::~PostView() {
 	deleteAndZero(labelAccount_);
	deleteAndZero(labelUser_);
	deleteAndZero(labelDesc_);
	deleteAndZero(labelValue_);

}

void PostView::resized()
{
	static const int boundary 		= 10;
	static const int accountWidth = 100;
	static const int userWidth    = 60;
	static const int valWidth     = 120;
	static const int height       = 30;

    int descWidth = getWidth() - 5*boundary-accountWidth-userWidth-valWidth;
    int pos = boundary;
    labelAccount_->setBounds(pos,0, accountWidth, height);
    pos += boundary + accountWidth;
    labelUser_->setBounds(pos,0, userWidth, height);
    pos += boundary + userWidth;
    labelDesc_->setBounds(pos,0, descWidth, height);
    pos += boundary + descWidth;
    labelValue_->setBounds(pos,0, valWidth, height);
}

void PostView::visibilityChanged()
{
}

void PostView::paint (Graphics& g)
{
}
