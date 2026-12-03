/*
 * DeleteAccountDialog.cpp
 *
 *  Created on: 04/11/2010
 *      Author: kbp
 */

#include "RenameAccountDialog.h"

RenameAccountDialog::RenameAccountDialog(DataBase::AccountType selected)
  : okButton(0)
  , cancelButton(0)
  , typeCombo(0)
  , accountCombo(0)
  , focusGiven(false)
  , newAccountName(0)
{
	addAndMakeVisible(okButton = new TextButton(TRANS("OK")));
    okButton->addListener(this);

	addAndMakeVisible(cancelButton = new TextButton(TRANS("Cancel")));
    cancelButton->addListener(this);

	addAndMakeVisible(typeCombo = new ComboBox("typeCombo"));
	typeCombo->addItem(TRANS("Real"),1);
	typeCombo->addItem(TRANS("Virtual"),2);
	typeCombo->setSelectedId(selected == DataBase::RealAccount ? 1: 2);
    typeCombo->setWantsKeyboardFocus(true);
    typeCombo->addListener(this);

    addAndMakeVisible(accountCombo = new ComboBox("accountCombo"));
    accountCombo->setWantsKeyboardFocus(true);
    updateAccountCombo();

    addAndMakeVisible(newAccountName = new TextEditor("newNameEditor"));
    newAccountName->setWantsKeyboardFocus(true);

	centreWithSize(500,200);
	setVisible(true);
    setAlwaysOnTop(true);

}

RenameAccountDialog::~RenameAccountDialog() {
	  deleteAndZero(okButton);
	  deleteAndZero(cancelButton);
	  deleteAndZero(newAccountName);
	  deleteAndZero(typeCombo);
	  deleteAndZero(accountCombo);
}
// =================================================
// Component
void RenameAccountDialog::focusGained(FocusChangeType cause) {}

void RenameAccountDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}
void RenameAccountDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	okButton->setBounds(getWidth()-2*(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	cancelButton->setBounds(getWidth()-(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	typeCombo->setBounds(boundary, boundary, (getWidth()-3*boundary)/2,buttonHeight);
	accountCombo->setBounds(boundary, 2*boundary+buttonHeight, getWidth()-2*boundary, buttonHeight);
	newAccountName->setBounds(boundary, 3*boundary+2*buttonHeight, getWidth()-2*boundary, buttonHeight);
}

void RenameAccountDialog::visibilityChanged() {}

// ==============================================================
// ButtonListener
void RenameAccountDialog::buttonClicked (Button* buttonThatWasClicked)
{
	bool terminate = false;
	if (buttonThatWasClicked == okButton)
	{
		int accId = accountCombo->getSelectedId();
		DataBase::AccountType type = (typeCombo->getSelectedId() == 1 ? DataBase::RealAccount : DataBase::VirtualAccount);
		if (accId)
		{
			accId--; // Go from combo to db idx
			// Check if new name is unique
			String newName = newAccountName->getText().trim();
			DataBase& db = SingletonDataBase::Instance();
			if (newName.isEmpty())
			{
				AlertWindow::showMessageBox(AlertWindow::InfoIcon, TRANS("Empty name"),TRANS("Please enter a new account name"), "OK");
			}
			else if (newName == db.accountGet(type, accId)->nameGet())
			{
				terminate = true; // Name unchanged - nothing to do
			}
			else
			{
				bool clash = false;
				for(int i=0; i < db.size(type); i++)
				{
					if (newName == db.accountGet(type, i)->nameGet())
					{
						AlertWindow::showMessageBox(AlertWindow::InfoIcon, TRANS("Name clash"),TRANS("Account names must be unique"), "OK");
						clash = true;
						break;
					}
				}
				if (! clash)
				{
					db.accountGet(type, accId)->nameSet(newName);
					terminate = true;
				}
			}
		}
	}
	else if (buttonThatWasClicked == cancelButton)
	{
		terminate = true;
	}

	if (terminate)
	{
		DialogWindow* dw = findParentComponentOfClass<DialogWindow>();

		if (dw != 0)
		{
			dw->exitModalState (1234);
		}
	}

}

// =========================================================
// ComboBoxListener
void RenameAccountDialog::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	if (comboBoxThatHasChanged == typeCombo)
	{
		updateAccountCombo();
    	resized();
	}
}


void RenameAccountDialog::updateAccountCombo()
{
	// If not first time - better remove all entries first
	accountCombo->clear();
	DataBase::AccountType type = (typeCombo->getSelectedId() == 1 ? DataBase::RealAccount : DataBase::VirtualAccount);
    int disabledCnt=0;
    DataBase& db = SingletonDataBase::Instance();
	for(int i=0; i< db.size(type);i++)
    {
    	accountCombo->addItem(db.accountGet(type,i)->nameGet(),i+1);
    }
   	accountCombo->setTextWhenNoChoicesAvailable(TRANS("No accounts to rename"));
   	accountCombo->setText(TRANS("Select account to rename"));
   	okButton->setEnabled(true);
}
