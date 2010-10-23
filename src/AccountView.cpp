/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"

AccountView::AccountView(Account *account)
: account(account)
{
	DBG("Create AccountView");
	// TODO Auto-generated constructor stub
	addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

	table->setColour(ListBox::outlineColourId, Colours::grey);
	table->setOutlineThickness(1);

	table->getHeader()->addColumn(T("Desc"), 1, 100, 25,TableHeaderComponent::defaultFlags);
	table->getHeader()->addColumn(T("User"), 2, 100, 25,TableHeaderComponent::defaultFlags);
	//table->getHeader()->addColumn(T("Value"), 3, 200, 100,-1);
	//table->getHeader()->addColumn(T("Balance"), 4, 200, 100,-1);
    table->getHeader()->setColumnVisible(1,true);
}

AccountView::~AccountView() {
	// TODO Auto-generated destructor stub
	deleteAllChildren();

}

void AccountView::paint(Graphics &g){
	DBG("AccountView::paint");
	repaint();
}

void AccountView::resized(){
	DBG("AccountView::resized");
	table->setBounds(400,200,300,200);
}


int AccountView::getNumRows() {
//	return 10;
	DBG("AccountView::getNumRows");
	return account->size();

}

void AccountView::paintRowBackground (	Graphics& g,
										int rowNumber,
										int width,
										int height,
										bool rowIsSelected)
{
	DBG("PAintRowBackground");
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
	DBG("paintCell");
	g.setColour (Colours::black);

	/*
	if (rowNumber == 1)
	{
		if (columnId == 4)
		{
			g.drawText(String(account->startValUncheckedGet(),2),2,0,width-4, height, Justification::centredLeft, true);
		}
	}
	else if (rowNumber == getNumRows()-1)
	{
		if (columnId = 4)
		{
			g.drawText(String(account->startValUncheckedGet(),2),2,0,width-4, height, Justification::centredLeft, true);
		}
	}
	else
	{
		Post *post = account->postGet(rowNumber-1);
		String text = String(columnId);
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
		g.drawText(text,2,0,width-4, height, Justification::centredLeft, true);

	}
	*/
	g.drawText(T("SSS"),2,0,width-4, height, Justification::centredLeft, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));


}

