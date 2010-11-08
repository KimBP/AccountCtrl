/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"

AccountView::AccountView(Account *account)
: account(account)
, startVal(0)
, table(0)
{
	setName(T("AccountView"));

	if (account)
	{
		addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

		startVal = account->startValGet();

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
}

AccountView::~AccountView()
{
	deleteAndZero(table);
}

void AccountView::paint(Graphics &g)
{
}

void AccountView::resized()
{
	if (table)
	{
		table->setBounds(0,0,getWidth(),getHeight());
	}
}


int AccountView::getNumRows() {
	if (table)
	{
		return postViewArr.size() + 1;
	}
	else
	{
		return 0;
	}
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

	Justification just = Justification::centredLeft;

	if (rowNumber == 0)
	{
		if (columnId == 1)
		{
			text=T("Primo Balance");
		}
		if (columnId == 4)
		{
			text=String(startVal,2)+T("  ");
			just = Justification::centredRight;
		}
	}
	else
	{
		if (table)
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
				text = String(postView->post->getValue(),2)+T("  ");
				just = Justification::centredRight;
				break;
			case 4:
				text= String(postView->balance,2)+T("  ");
				just = Justification::centredRight;
				break;
			default:
				text= T("error");
			}

		}
	}
	g.drawText(text,2,0,width-4, height, just, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));
}

