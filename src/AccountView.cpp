/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"

AccountView::AccountView(Component *owner, Account *account)
: account(account)
{
	setName(T("AccountView"));

	DBG("Create AccountView");
	// TODO Auto-generated constructor stub
	owner->addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

	table->setColour(ListBox::outlineColourId, Colours::grey);
	table->setOutlineThickness(1);

	table->getHeader()->addColumn(T("Desc"), 1, 200, 100,-1);
	table->getHeader()->addColumn(T("User"), 2, 50, 25,-1);
	table->getHeader()->addColumn(T("Value"), 3, 100, 50,-1);
	table->getHeader()->addColumn(T("Balance"), 4, 100, 50,-1);
}

AccountView::~AccountView() {
	// TODO Auto-generated destructor stub
	deleteAllChildren();

}

void AccountView::paint(Graphics &g){
	repaint();
}

void AccountView::resized(){
	table->setBounds(300,100,400,400);
}


int AccountView::getNumRows() {
	return account->size()+2;
}

void AccountView::paintRowBackground (	Graphics& g,
										int rowNumber,
										int width,
										int height,
										bool rowIsSelected)
{
    if (rowIsSelected)
           g.fillAll (Colours::lightblue);
}

void AccountView::paintCell (	Graphics &g,
								int rowNumber,
								int columnId,
								int width,
								int height,
								bool rowIsSelected)
{
    String text=T("");
	g.setColour (Colours::black);

	if (rowNumber == 0)
	{
		if (columnId == 1)
		{
			text=T("Primo Balance");
		}
		if (columnId == 4)
		{
			text=String(account->startValUncheckedGet(),2);
		}
	}
	else if (rowNumber == getNumRows()-1)
	{
		if (columnId == 1)
		{
			text=T("Balance");
		}
		if (columnId = 4)
		{
			text=String(account->startValUncheckedGet(),2);
		}
	}
	else
	{
		Post *post = account->postGet(rowNumber-1);
		switch (columnId)
		{
		case 1:
			text = post->getDesc();
			break;
		case 2:
			text = post->getUser();
			break;
		case 3:
			text = String(post->getValue());
			break;
		case 4:
			text= T("to come");
			break;
		default:
			text= T("error");
		}
	}
	g.drawText(text,2,0,width-4, height, Justification::centredLeft, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));


}

