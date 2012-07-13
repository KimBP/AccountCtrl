/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "ApplyBudgetDialog.h"
#include "dateObj.h"

ApplyBudgetDialog::ApplyBudgetDialog(DataBase *db, Options& options)
: db_(db)
, okButton(0)
, cancelButton(0)
, monthCombo(0)
, focusGiven(false)
, options(options)
{
	addAndMakeVisible(okButton = new TextButton(TRANS("OK"),T("okButton")));
	okButton->addListener(this);

	addAndMakeVisible(cancelButton = new TextButton(TRANS("Cancel"),T("cancelButton")));
	cancelButton->addListener(this);


    addAndMakeVisible(monthCombo = new ComboBox(T("monthCombo")));
	for(int i=1; i <= 12;i++)
	{
		monthCombo->addItem(String(i),i);
	}
	dateObj today;
	if (today.getDay() < 15)
	{
		monthCombo->setSelectedId(today.getMonth());
	}
	else if (today.getMonth() < 12)
	{
		monthCombo->setSelectedId(today.getMonth()+1);
	}
	else
	{
		monthCombo->setSelectedId(1);
	}
    monthCombo->setWantsKeyboardFocus(true);

    centreWithSize(options.listHeightGet(),options.listWidthGet());
	setVisible(true);
    setAlwaysOnTop(true);

}

ApplyBudgetDialog::~ApplyBudgetDialog()
{
	deleteAndZero(okButton);
	deleteAndZero(cancelButton);
	deleteAndZero(monthCombo);
}


// ==============================================================
// Component
void ApplyBudgetDialog::focusGained(FocusChangeType cause) {}
void ApplyBudgetDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}

void ApplyBudgetDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	monthCombo->setBounds(boundary,boundary, buttonWidth, buttonHeight);
	okButton->setBounds(getWidth()-2*buttonWidth-2*boundary ,boundary, buttonWidth,buttonHeight);
	cancelButton->setBounds(getWidth()-1*buttonWidth-1*boundary ,boundary, buttonWidth,buttonHeight);

	options.listWidthSet(getWidth());
	options.listHeightSet(getHeight());
}

void ApplyBudgetDialog::visibilityChanged(){}

// ==============================================================
// ButtonListener
void ApplyBudgetDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (okButton == buttonThatWasClicked)
	{
		int month = monthCombo->getSelectedId()-1;

		dateObj date;
		date.setMonth(month);
		date.setDay(1); // Alway go for the first day in month

		unsigned int transId = db_->nextTransactionId();

		String desc = TRANS("Budget for")+" "+date.getMonthAsString();
		String user = TRANS("Budget");

		for (int i = 0; i < db_->size(DataBase::RealAccount); i++)
		{
			Account* acc = db_->accountGet(DataBase::RealAccount, i);

			if (acc->getBudget(month) != 0.00 )
			{
				acc->addPost(new Post (acc->getBudget(month), desc, transId, user));
			}
		}
		for (int i = 0; i < db_->size(DataBase::VirtualAccount); i++)
		{
			Account* acc = db_->accountGet(DataBase::VirtualAccount, i);

			if (acc->getBudget(month) != 0.00 )
			{
				acc->addPost(new Post (acc->getBudget(month), desc, transId, user));
			}
		}
	}


	{
    	DialogWindow* dw = findParentComponentOfClass ((DialogWindow*) 0);

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}

}

    /*
NewPostDialog::~NewPostDialog() {
	  deleteAndZero(addButton);
	  deleteAndZero(endButton);
	  deleteAndZero(realPost);
	  deleteAndZero(virtPost);
	  deleteAndZero(dateComp);
}

void NewPostDialog::focusGained(FocusChangeType cause)
{
}

void NewPostDialog::visibilityChanged()
{
	if (isVisible())
	{

	}
	else
	{
	}
}
void NewPostDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}

void NewPostDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	addButton->setBounds(getWidth()-2*buttonWidth-2*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	endButton->setBounds(getWidth()-1*buttonWidth-1*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	dateComp->setBounds (0,getHeight()-boundary-buttonHeight, getWidth()-3*boundary-2*buttonWidth, buttonHeight);
	realPost->setBounds (0,0,getWidth(),buttonHeight);
	virtPost->setBounds (0,2*boundary+buttonHeight,getWidth(),buttonHeight);
}

// ==============================================================
// ButtonListener
void NewPostDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (addButton == buttonThatWasClicked)
	{
		dateObj& date = dateComp->getDate();
		realPost->doPost(date);
		virtPost->doPost(date);
		firstTimeRealValChanged = true;
	}
	else if (endButton == buttonThatWasClicked)
	{
    	DialogWindow* dw = findParentComponentOfClass ((DialogWindow*) 0);

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}

}

// ==============================================================
// NewPostComListener
void NewPostDialog::valChanged (NewPostCom* newPostCom, double val)
{
	if (newPostCom == realPost)
	{
		if (firstTimeRealValChanged && val != 0)
		{
			virtPost->setVal(val);
			firstTimeRealValChanged = false;
		}
	}
}
*/
