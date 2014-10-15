/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "ApplyBudgetDialog.h"
#include "dateObj.h"
#include "Options.h"
#include "DataBase.h"


ApplyBudgetDialog::ApplyBudgetDialog()
: okButton(0)
, cancelButton(0)
, monthCombo(0)
, focusGiven(false)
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

    centreWithSize(500,200);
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

		DataBase& db = SingletonDataBase::Instance();
		unsigned int transId = db.nextTransactionId();

		String desc = TRANS("Budget for")+" "+date.getMonthAsString();
		String user = TRANS("Budget");

		for (int i = 0; i < db.size(DataBase::RealAccount); i++)
		{
			Account* acc = db.accountGet(DataBase::RealAccount, i);

			if (acc->getBudget(month) != 0.00 )
			{
				acc->addPost(new Post (acc->getBudget(month), desc, transId, user));
			}
		}
		for (int i = 0; i < db.size(DataBase::VirtualAccount); i++)
		{
			Account* acc = db.accountGet(DataBase::VirtualAccount, i);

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

