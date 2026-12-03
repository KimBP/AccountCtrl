/*
 * AccountView.cpp
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#include "AccountView.h"
#include "Valeur.h"
#include "TransactionView.h"

AccountView::AccountView(Account *account,bool viewChecked, bool viewCheck, bool allowCheck)
: account(account)
, startVal(0)
, table(0)
, viewChecked_(viewChecked)
, viewCheck_(viewCheck)
, allowCheck_(allowCheck)
{
	setName("AccountView");

	if (account)
	{
		addAndMakeVisible(table = new TableListBox(account->nameGet(), this));

		if (allowCheck_)  {viewCheck_ = true; }

		startVal = account->startValGet();

		table->setColour(ListBox::outlineColourId, Colours::grey);
		table->setOutlineThickness(1);

		int colProperty = TableHeaderComponent::defaultFlags;

		table->getHeader().addColumn(TRANS("Date"), COL_DATE, 80, 25,-1,colProperty);
		table->getHeader().addColumn(TRANS("User"), COL_USER, 50, 25,-1,colProperty);
		table->getHeader().addColumn(TRANS("Desc"), COL_DESC, 200, 100,-1,colProperty);
		table->getHeader().addColumn(TRANS("Value"), COL_VAL, 100, 50,-1,colProperty);
		table->getHeader().addColumn(TRANS("Balance"), COL_BAL, 100, 50,-1, colProperty);
		if(viewCheck_)
		{
			table->getHeader().addColumn(TRANS("Checked"), COL_CHECK, 40,40,-1, colProperty);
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
					postHolderArr.add(new PostHolder(post));
				}
			}
		}
		else // Show all
		{
			for(int i=0; i< account->size(); i++)
			{
				Post* post = account->postGet(i);
				postHolderArr.add(new PostHolder(post));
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
	int curBalance = startVal;
	for(int i=0; i < postHolderArr.size();i++)
	{
		curBalance = postHolderArr[i]->balanceSet(curBalance);
	}
}

int AccountView::getIdealWidth() const
{
	if (table == 0)
	{
		return 0;
	}
	return table->getHeader().getTotalWidth()
	     + 2 * table->getOutlineThickness()
	     + table->getViewport()->getScrollBarThickness();  // room for a vertical scroll bar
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
		return postHolderArr.size() + 1;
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
    String text;
	g.setColour (Colours::black);

	Justification just = Justification::centredLeft;
	if (rowNumber == 0)
	{
		if (columnId == COL_DESC)
		{
			text=TRANS("Primo Balance");
		}
		if (columnId == COL_BAL)
		{
			text = Valeur(startVal).asString();
			just = Justification::centredRight;
		}
	}
	else
	{
		if (table)
		{
			PostHolder *postHolder = postHolderArr[rowNumber-1];
			switch (columnId)
			{
			case COL_DATE:
				text = postHolder->post->getDate().getDateAsString();
				break;
			case COL_DESC:
				text = postHolder->post->getDesc();
				break;
			case COL_USER:
				text = postHolder->post->getUser();
				break;
			case COL_VAL:
			{
				text = Valeur(postHolder->post->getValue()).asString();
				just = Justification::centredRight;
				break;
			}
			case COL_BAL:
			{
				text = Valeur(postHolder->balance).asString();
				just = Justification::centredRight;
				break;
			}
			case COL_CHECK:
				break; // This is custom component - handled by refreshComponentForCell
			default:
				text= "error";
				break;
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
			PostHolder *postHolder = postHolderArr[rowNumber-1];
			PostCheckButton *checkButton = static_cast<PostCheckButton*>(existingComponentToUpdate);
			if (checkButton == 0)
			{ // Component not yet created. Let's do that
				checkButton = new PostCheckButton(postHolder->post, rowNumber);
				checkButton->setClickingTogglesState(allowCheck_);
				checkButton->addListener(this);
			}
			checkButton->setRowNumber(rowNumber);
			checkButton->setToggleState(postHolder->post->isChecked(), dontSendNotification);
			return checkButton;
		}
	}
	return 0;
}



void AccountView::sortOrderChanged(int newSortColumnId, bool isForwards)
{
  if (newSortColumnId == 0) return; // Can this happen?

  PostComparator comparator(newSortColumnId, isForwards);

  postHolderArr.sort(comparator);
  updateBalance();
  table->updateContent();

}

void AccountView::buttonClicked (Button* buttonThatWasClicked)
{
	PostCheckButton* checkButton = static_cast<PostCheckButton*>(buttonThatWasClicked);
	int rowNumber = checkButton->getRowNumber();

	Post *post = postHolderArr[rowNumber-1]->post;
	post->check(buttonThatWasClicked->getToggleState());

	account->pollute();
}

void AccountView::cellClicked(int row, int colId, const MouseEvent& e)
{

//	if (accOverviewListener)
//	{
//		accOverviewListener->rowSelected(this, row);
//	}

	enum {
		LIST_TRANSACTION=1,
	};
	if (e.mods.isRightButtonDown())
	{
		bool update=false;
		PopupMenu m;
//		Account* acc = db.accountGet(accType, row);

		m.addItem(LIST_TRANSACTION, TRANS("List transaction"));
		switch (m.showAt(Rectangle<int>  (e.getMouseDownScreenX(),e.getMouseDownScreenY(),0,0)))
		{
		case LIST_TRANSACTION:
		{
			Post *post = postHolderArr[row-1]->post;

			TransactionView* transactionView = new TransactionView (post->getTransId());
			//transactionView->setBounds(0,0,500,400);
			DialogWindow::showModalDialog("Transaction: " +String(post->getTransId()), transactionView, this, Colour (0xffc1d0ff),true,true,true);
			delete transactionView;

//			bool res = AlertWindow::showOkCancelBox(AlertWindow::WarningIcon, TRANS("Removing checked posts"),infoText);
			break;
		}
//		case LIST_ALL:
		{
//			AccountView* accountView = new AccountView (acc,true,true,true);
//			accountView->setBounds(0,0,options.listWidthGet(), options.listHeightGet());
//	    	DialogWindow::showModalDialog(acc->nameGet(), accountView, this, Colour (0xffc1d0ff),true,true,true);
//	    	update=true;
//	    	options.listHeightSet(accountView->getHeight());
//	    	options.listWidthSet(accountView->getWidth());
//	    	delete accountView;
//			break;
		}
		default:
			break;
		}
//		if (accOverviewListener && update)
		{
//			accOverviewListener->rowSelected(this, row);
		}
	}
}

