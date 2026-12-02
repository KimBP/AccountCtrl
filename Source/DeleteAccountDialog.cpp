/*
 * DeleteAccountDialog.cpp
 *
 *  Created on: 04/11/2010
 *      Author: kbp
 */

#include "DeleteAccountDialog.h"

DeleteAccountDialog::DeleteAccountDialog(DataBase::AccountType selected,
												bool acceptNonEmpty)
  : okButton(0)
  , cancelButton(0)
  , acceptNonEmptyToggle(0)
  , typeCombo(0)
  , accountCombo(0)
  , focusGiven(false)
{
	addAndMakeVisible(okButton = new TextButton(TRANS("OK")));
    okButton->addListener(this);

	addAndMakeVisible(cancelButton = new TextButton(TRANS("Cancel")));
    cancelButton->addListener(this);

    addAndMakeVisible(acceptNonEmptyToggle = new ToggleButton(TRANS("Accept Delete of none-empty account")));
    acceptNonEmptyToggle->addListener(this);
    acceptNonEmptyToggle->setToggleState(acceptNonEmpty, dontSendNotification);

	addAndMakeVisible(typeCombo = new ComboBox("typeCombo"));
	typeCombo->addItem(TRANS("Real"),1);
	typeCombo->addItem(TRANS("Virtual"),2);
	typeCombo->setSelectedId(selected == DataBase::RealAccount ? 1: 2);
    typeCombo->setWantsKeyboardFocus(true);
    typeCombo->addListener(this);

    addAndMakeVisible(accountCombo = new ComboBox("accountCombo"));
    accountCombo->setWantsKeyboardFocus(true);
    updateAccountCombo();

	centreWithSize(500,200);
	setVisible(true);
    setAlwaysOnTop(true);

}

DeleteAccountDialog::~DeleteAccountDialog() {
	  deleteAndZero(okButton);
	  deleteAndZero(cancelButton);
	  deleteAndZero(acceptNonEmptyToggle);
	  deleteAndZero(typeCombo);
	  deleteAndZero(accountCombo);
}
// =================================================
// Component
void DeleteAccountDialog::focusGained(FocusChangeType cause)
{

}
void DeleteAccountDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}
void DeleteAccountDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	okButton->setBounds(getWidth()-2*(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	cancelButton->setBounds(getWidth()-(boundary+buttonWidth), getHeight()-(boundary+buttonHeight), buttonWidth, buttonHeight);
	typeCombo->setBounds(boundary, boundary, (getWidth()-3*boundary)/2,buttonHeight);
	acceptNonEmptyToggle->setBounds(2*boundary+(getWidth()-3*boundary)/2, boundary, (getWidth()-3*boundary)/2,buttonHeight);
	accountCombo->setBounds(boundary, 2*boundary+buttonHeight, getWidth()-2*boundary, buttonHeight);

}
void DeleteAccountDialog::visibilityChanged()
{

}

// ==============================================================
// ButtonListener
void DeleteAccountDialog::buttonClicked (Button* buttonThatWasClicked)
{
	bool terminate = false;
	if (buttonThatWasClicked == okButton)
	{
		int accId = accountCombo->getSelectedId();
		DataBase::AccountType type = (typeCombo->getSelectedId() == 1 ? DataBase::RealAccount : DataBase::VirtualAccount);
		SingletonDataBase::Instance().accountDelete(type, accountCombo->getItemText(accountCombo->getSelectedItemIndex()));
		terminate = true;
	}
	else if (buttonThatWasClicked == cancelButton)
	{
		terminate = true;
	}
	else if (buttonThatWasClicked == acceptNonEmptyToggle)
	{
		updateAccountCombo();
    	resized();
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
void DeleteAccountDialog::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	if (comboBoxThatHasChanged == typeCombo)
	{
		updateAccountCombo();
    	resized();
	}
}


void DeleteAccountDialog::updateAccountCombo()
{
	// If not first time - better remove all entries first
	accountCombo->clear();
	DataBase& db = SingletonDataBase::Instance();
	DataBase::AccountType type = (typeCombo->getSelectedId() == 1 ? DataBase::RealAccount : DataBase::VirtualAccount);
    int disabledCnt=0;
	for(int i=0; i< db.size(type);i++)
    {
		//accountCombo->addItem(db->accountGet(type,i)->nameGet(),i+1);

    	if (!acceptNonEmptyToggle->getToggleState())
    	{
    		if (db.accountGet(type,i)->endValGet() != 0)
    		{
				//accountCombo->setItemEnabled(i+1, false);
				disabledCnt++;
    			continue;
    		}
    	}
    	accountCombo->addItem(db.accountGet(type,i)->nameGet(),i+1);
    }
   	accountCombo->setTextWhenNoChoicesAvailable(TRANS("No empty accounts to delete"));
    if (disabledCnt != accountCombo->getNumItems())
   	{
    	accountCombo->setText(TRANS("Select account to delete"));
    	okButton->setEnabled(true);
    }
    else
    { // Nothing to select
    	okButton->setEnabled(false);
    }
}
