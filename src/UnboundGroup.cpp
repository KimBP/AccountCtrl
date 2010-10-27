/*
 * UnboundGroup.cpp
 *
 *  Created on: 27/10/2010
 *      Author: kbp
 */

#include "UnboundGroup.h"

UnboundGroup::UnboundGroup(const String & labelText)
: GroupComponent(T("UnboundGr"),labelText)
, valLabel(0)
{
   addAndMakeVisible(valLabel = new Label(T("UnboundLabel"),T("0,00")));
   valLabel->setJustificationType(Justification::centredRight);
   setColour(GroupComponent::outlineColourId, Colours::black);
   setColour(GroupComponent::textColourId, Colours::black);

   //table->setColour(ListBox::backgroundColourId,Colour(0xffc1d0ff));
}

UnboundGroup::~UnboundGroup() {
	deleteAndZero(valLabel);
}

void UnboundGroup::setVal(double val)
{
	valLabel->setText(String(val,2)+T("  "), true);
}

void UnboundGroup::resized()
{
	static const int balanceHeight = 20;
	static const int boundary = 20;

	GroupComponent::resized();
	valLabel->setFont(balanceHeight*0.7f);
	valLabel->setBounds(boundary, boundary,getWidth()-2*boundary, balanceHeight);
}
