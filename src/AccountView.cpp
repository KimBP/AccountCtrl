/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"

AccountView::AccountView(Component *owner, Account *account, int xMin,int yMin, int xBorder, int yBorder)
: account(account)
  , startVal(account->startValGet())
  , owner(owner)
  , xMin(xMin)
  , yMin(yMin)
  , xBorder(xBorder)
  , yBorder(yBorder)
{
	setName(T("AccountView")+account->nameGet());

	// TODO Auto-generated constructor stub
	owner->addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

	table->setColour(ListBox::outlineColourId, Colours::grey);
	table->setOutlineThickness(1);

	table->getHeader()->addColumn(T("Desc"), 1, 200, 100,-1);
	table->getHeader()->addColumn(T("User"), 2, 50, 25,-1);
	table->getHeader()->addColumn(T("Value"), 3, 100, 50,-1);
	table->getHeader()->addColumn(T("Balance"), 4, 100, 50,-1);

	for(int i=0; i< account->size(); i++)
	{
		Post* post = account->postGet(i);
		if(post->isChecked())
		{
			startVal += post->getValue();
		}
		else
		{
			postViewArr.add(new PostView(post));
		}
	}
	double curBalance = startVal;
	for(int i=0; i < postViewArr.size();i++)
	{
		curBalance = postViewArr[i]->balanceSet(curBalance);
	}
}

AccountView::~AccountView() {
	owner->removeChildComponent(table);
	deleteAllChildren();
	delete table;
}

void AccountView::paint(Graphics &g){
	repaint();
}

void AccountView::resized(){
	int xlen = owner->getWidth() - xMin - xBorder;
	int ylen = owner->getHeight() - yMin - yBorder;

	table->setBounds(xMin,yMin,xlen,ylen);
}


int AccountView::getNumRows() {
	return postViewArr.size() + 1;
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
			text=String(startVal,2);
		}
	}
	else
	{
		PostView *postView = postViewArr[rowNumber-1];
		switch (columnId)
		{
		case 1:
			text = postView->post->getDesc();
			break;
		case 2:
			text = postView->post->getUser();
			break;
		case 3:
			text = String(postView->post->getValue(),2);
			break;
		case 4:
			text= String(postView->balance,2);
			break;
		default:
			text= T("error");
		}
	}
	g.drawText(text,2,0,width-4, height, Justification::centredLeft, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));
}

