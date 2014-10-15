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
	addAndMakeVisible(labelAccount_ = new Label(T("Name"), post_->getAccount().nameGet()) );
	addAndMakeVisible(labelUser_ = new Label(T("User"), post_->getUser() ) );
	addAndMakeVisible(labelDesc_ = new Label(T("Desc"), post_->getDesc() ) );
	addAndMakeVisible(labelValue_ = new Label(T("Value"), Valeur(post->getValue() ).asString()));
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
