/*
 * AddAccountDialog.cpp
 *
 *  Created on: 01/11/2010
 *      Author: kbp
 */

#include "AddAccountDialog.h"
#include "Account.h"

AddAccountDialog::AddAccountDialog(DataBase::AccountType selected)
 : applyButton(0)
 , cancelButton(0)
 , accNameEditor(0)
 , typeCombo(0)
 , focusGiven(false)
{
	addAndMakeVisible(applyButton = new TextButton(TRANS("Apply")));
    applyButton->addListener(this);

	addAndMakeVisible(cancelButton = new TextButton(TRANS("Cancel")));
    cancelButton->addListener(this);

	addAndMakeVisible(accNameEditor = new TextEditor("accNameEditor"));
	accNameEditor->setMultiLine(false);
	accNameEditor->setText(TRANS("enter name of new account"));
	accNameEditor->setSelectAllWhenFocused(true);

	addAndMakeVisible(typeCombo = new ComboBox("typeCombo"));
	typeCombo->addItem(TRANS("Real"),1);
	typeCombo->addItem(TRANS("Virtual"),2);
	typeCombo->setSelectedId(selected == DataBase::RealAccount ? 1: 2);
    typeCombo->setWantsKeyboardFocus(true);

	centreWithSize(500,200);
	setVisible(true);
    setAlwaysOnTop(true);
}

AddAccountDialog::~AddAccountDialog()
{
	deleteAndZero(applyButton);
	deleteAndZero(cancelButton);
	deleteAndZero(accNameEditor);
	deleteAndZero(typeCombo);
}


// =================================================
// Component
void AddAccountDialog::focusGained(FocusChangeType cause)
{

}
void AddAccountDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}

void AddAccountDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	applyButton->setBounds(getWidth()-2*(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	cancelButton->setBounds(getWidth()-(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	accNameEditor->setBounds(boundary,boundary, getWidth()-2*boundary,buttonHeight);
	typeCombo->setBounds(boundary, 2*boundary+buttonHeight, getWidth()-2*boundary,buttonHeight);
}

void AddAccountDialog::visibilityChanged()
{

}

// ==============================================================
// ButtonListener
void AddAccountDialog::buttonClicked (Button* buttonThatWasClicked)
{
	bool terminate = true;

	if (applyButton == buttonThatWasClicked)
	{
		DataBase::AccountType accType = (typeCombo->getSelectedId() == 1 ? DataBase::RealAccount : DataBase::VirtualAccount);

		String accountName = accNameEditor->getText().trim();

		if (accountName.isEmpty())
		{
			AlertWindow::showMessageBox(AlertWindow::InfoIcon,
										TRANS("Empty name"),
										TRANS("Please enter an account name"),
										TRANS("OK"));
		}
		else if (false == SingletonDataBase::Instance().accountCreate(accType, accountName))
		{
			// accountCreate only fails when the name is already in use
			AlertWindow::showMessageBox(AlertWindow::InfoIcon,
										TRANS("Name clash"),
										TRANS("An account with that name already exists"),
										TRANS("OK"));
		}
		terminate = false;
	}
    // No need to check for cancelButton at the moment

	if (terminate)
	{
		DialogWindow* dw = findParentComponentOfClass<DialogWindow>();

		if (dw != 0)
		{
			dw->exitModalState (1234);
		}
	}
}


