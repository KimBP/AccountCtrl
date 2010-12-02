/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"

AccountView::AccountView(Account *account,bool viewChecked, bool viewCheck, bool allowCheck)

: account(account)
, startVal(0)
, table(0)
, viewChecked_(viewChecked)
, viewCheck_(viewCheck)
, allowCheck_(allowCheck)
//, postCheckButtonCnt_(0)
{
	setName(T("AccountView"));

	if (account)
	{
		addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

		if (allowCheck_)  {viewCheck_ = true; }

		startVal = account->startValGet();

		table->setColour(ListBox::outlineColourId, Colours::grey);
		table->setOutlineThickness(1);

		int colProperty = TableHeaderComponent::defaultFlags;

		table->getHeader()->addColumn(T("Date"), COL_DATE, 80, 25,-1,colProperty);
		table->getHeader()->addColumn(T("User"), COL_USER, 50, 25,-1,colProperty);
		table->getHeader()->addColumn(T("Desc"), COL_DESC, 200, 100,-1,colProperty);
		table->getHeader()->addColumn(T("Value"), COL_VAL, 100, 50,-1,colProperty);
		table->getHeader()->addColumn(T("Balance"), COL_BAL, 100, 50,-1, colProperty);
		if(viewCheck_)
		{
			table->getHeader()->addColumn(T("Checked"), COL_CHECK, 40,40,-1, colProperty);
		}

		if (!viewChecked_)
		{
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
		}
		else // Show all
		{
			for(int i=0; i< account->size(); i++)
			{
				Post* post = account->postGet(i);
				postViewArr.add(new PostView(post));
			}
		}

		updateBalance();
		table->autoSizeAllColumns();
	}
}

AccountView::~AccountView()
{
	deleteAndZero(table);
}

void AccountView::updateBalance()
{
	double curBalance = startVal;
	for(int i=0; i < postViewArr.size();i++)
	{
		curBalance = postViewArr[i]->balanceSet(curBalance);
	}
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
		if (columnId == COL_DESC)
		{
			text=T("Primo Balance");
		}
		if (columnId == COL_BAL)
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
			case COL_DATE:
				text = postView->post->getDate().getDateAsString();
				break;
			case COL_DESC:
				text = postView->post->getDesc();
				break;
			case COL_USER:
				text = postView->post->getUser();
				break;
			case COL_VAL:
				text = String(postView->post->getValue(),2)+T("  ");
				just = Justification::centredRight;
				break;
			case COL_BAL:
				text= String(postView->balance,2)+T("  ");
				just = Justification::centredRight;
				break;
			case COL_CHECK:
				break; // This is custom component - handled by refreshComponentForCell
			default:
				text= T("error");
			}

		}
	}
	g.drawText(text,2,0,width-4, height, just, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));
}

Component *AccountView::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
	if (rowNumber != 0 && table)
	{
		if (columnId == COL_CHECK)
		{
			PostView *postView = postViewArr[rowNumber-1];
			//DBG(T("Refresh row: ")+String(rowNumber));
			PostCheckButton *checkButton = static_cast<PostCheckButton*>(existingComponentToUpdate);
			if (checkButton == 0)
			{ // Component not yet created. Let's do that
				checkButton = new PostCheckButton(postView->post, rowNumber);
				checkButton->setClickingTogglesState(allowCheck_);
				checkButton->addButtonListener(this);
				//postCheckButtonCnt_++;
				//DBG (T("Creating PostCheckButton number ")+String(postCheckButtonCnt_));
			}
			checkButton->setRowNumber(rowNumber);
			//DBG(T("Post refresh: ")+postView->post->getDesc());
			String status = (postView->post->isChecked() ? "Checked":"Unchecked");
			//DBG(T("  State: ")+status);
			checkButton->setToggleState(postView->post->isChecked(), false );
			return checkButton;
		}
	}
	return 0;
}



void AccountView::sortOrderChanged(int newSortColumnId, bool isForwards)
{
  if (newSortColumnId == 0) return; // Can this happen?

  PostComparator comparator(newSortColumnId, isForwards);

  postViewArr.sort(comparator);
  updateBalance();
  table->updateContent();

}

void AccountView::buttonClicked (Button* buttonThatWasClicked)
{
	PostCheckButton* checkButton = static_cast<PostCheckButton*>(buttonThatWasClicked);
	int rowNumber = checkButton->getRowNumber();

	Post *post = postViewArr[rowNumber-1]->post;
	post->check(buttonThatWasClicked->getToggleState());

	//DBG(T("Clicked line: ")+String(rowNumber));
	//DBG(T("  For post: ")+post->getDesc());
	String butStat = (buttonThatWasClicked->getToggleState()?"Clicked":"Not clicked");
	//DBG(T("  Button state")+butStat);
	String postStat = (post->isChecked() ? "Checked":"Unchecked");
	//DBG(T("  Post State: ")+postStat);

	account->pollute();
}

