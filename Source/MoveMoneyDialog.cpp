/*
 * MoveMoneyDialog.cpp
 *
 *  Created on: 2/12/2010
 *      Author: kbp
 */

#include "MoveMoneyDialog.h"


MoveMoneyDialog::MoveMoneyDialog()
  : addButton(0)
  , endButton(0)
  , dateComp(0)
  , fromAccount(0)
  , toAccount(0)
  , descEditor(0)
  , userEditor(0)
  , valEditor(0)
  , accType(DataBase::RealAccount)
  , fromLabel(0)
  , toLabel(0)
  , focusGiven(false)
{
	addAndMakeVisible(valEditor = new ValeurEditor("valEditor"));
	//valEditor->setMultiLine(false);
    valEditor->setVal(0);
	//valEditor->setText(String("0.00"));
	//valEditor->setSelectAllWhenFocused(true);
	//valEditor->setInputRestrictions(0,String("0123456789.-,"));
	valEditor->addListener(this);

	addAndMakeVisible(descEditor = new TextEditor("descEditor"));
	descEditor->setMultiLine(false);
	descEditor->setText(TRANS("Enter your text here"));
	descEditor->setSelectAllWhenFocused(true);

	addAndMakeVisible(userEditor = new TextEditor("userEditor"));
	userEditor->setMultiLine(false);
	userEditor->setText(TRANS("User"));
	userEditor->setSelectAllWhenFocused(true);

	addAndMakeVisible(addButton = new TextButton(TRANS("Add"),"addButton"));
	addButton->addListener(this);

	addAndMakeVisible(endButton = new TextButton(TRANS("End"),"endButton"));
	endButton->addListener(this);

	addAndMakeVisible(dateComp = new DateComp());

	addAndMakeVisible(fromAccount = new ComboBox("fromCombo"));
	fromAccount->addListener(this);
	fromAccount->setEditableText (false);
	fromAccount->setJustificationType (Justification::centredLeft);
	updateComboAccount(fromAccount);

	addAndMakeVisible(toAccount = new ComboBox("toCombo"));
	toAccount->addListener(this);
	toAccount->setEditableText (false);
	toAccount->setJustificationType (Justification::centredLeft);
	updateComboAccount(toAccount);

	addAndMakeVisible(fromLabel = new Label ("fromLabel", TRANS("from account:")));
	fromLabel->attachToComponent(fromAccount, true);

	addAndMakeVisible(toLabel = new Label ("tLabel", TRANS("to account:")));
	toLabel->attachToComponent(toAccount,true);

	centreWithSize(550,5*boundary+4*buttonHeight);
	setVisible(true);
	setAlwaysOnTop(true);
}

MoveMoneyDialog::~MoveMoneyDialog() {
	  deleteAndZero(addButton);
	  deleteAndZero(endButton);
	  deleteAndZero(dateComp);
	  deleteAndZero(valEditor);
	  deleteAndZero(descEditor);
	  deleteAndZero(userEditor);
	  deleteAndZero(fromAccount);
	  deleteAndZero(toAccount);
	  deleteAndZero(fromLabel);
	  deleteAndZero(toLabel);
}

void MoveMoneyDialog::focusGained(FocusChangeType cause)
{
}

void MoveMoneyDialog::visibilityChanged()
{
	if (isVisible())
	{

	}
	else
	{
	}
}
void MoveMoneyDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}

void MoveMoneyDialog::resized()
{
    int descWidth = getWidth() - 4*boundary-valWidth-userWidth;
    int comboTotalWidth = (getWidth() - 3*boundary)/2;
    int lineHeight = boundary + buttonHeight;
    int posX;
    int posY = boundary;

    // Don't forget labels are attach to combo's
    posX = boundary+comboTotalWidth - comboWidth;
    fromAccount->setBounds(posX,posY, comboWidth,buttonHeight);

    posX = getWidth() - boundary - comboWidth;
    toAccount->setBounds(posX,posY, comboWidth,buttonHeight);

    posX = boundary;
    posY += lineHeight;
    userEditor->setBounds(posX,posY, userWidth, buttonHeight);

    posX += boundary + userWidth;
    descEditor->setBounds(posX,posY, descWidth, buttonHeight);

    posX += boundary + descWidth;
    valEditor->setBounds(posX,posY, valWidth, buttonHeight);

    posX = 0;
    posY += lineHeight;
	dateComp->setBounds (posX,posY, getWidth(), buttonHeight);

    posX = getWidth()-2*buttonWidth-2*boundary;
    posY += lineHeight;
	addButton->setBounds(posX ,posY, buttonWidth,buttonHeight);

	posX = getWidth() - 1*buttonWidth-1*boundary;
	endButton->setBounds(posX,posY, buttonWidth,buttonHeight);

}

void MoveMoneyDialog::updateComboAccount(ComboBox* combo, int selectedId)
{
	// If not first time - better remove all entries first
	combo->clear();

	DataBase& db = SingletonDataBase::Instance();
	if (combo == fromAccount)
	{ // Add all entries
		for(int i=0; i<db.size(DataBase::RealAccount);i++)
		{
			combo->addItem (db.accountGet(DataBase::RealAccount,i)->nameGet(),i+1);
		}
		combo->addSeparator();
		int realAccSize = db.size(DataBase::RealAccount);
		for(int i=0; i<db.size(DataBase::VirtualAccount);i++)
		{
			combo->addItem (db.accountGet(DataBase::VirtualAccount,i)->nameGet(),i+1+realAccSize);
		}
		if (selectedId == 0)
		{
			selectedId = 1;
		}
		if (selectedId <= db.size(DataBase::RealAccount))
		{
			accType = DataBase::RealAccount;
		}
		else
		{
			accType = DataBase::VirtualAccount;
		}
	}
	else if (combo == toAccount)
	{
		for (int i = 0; i < db.size(accType);i++)
		{
			combo->addItem (db.accountGet(accType,i)->nameGet(),i+1);
		}
		if (selectedId == 0 || selectedId > db.size(accType))
		{
			selectedId = 1;
		}
	}
    combo->setSelectedId (selectedId);
}

// ==============================================================
// ComboBoxListener
void MoveMoneyDialog::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	if (comboBoxThatHasChanged == fromAccount)
	{
		DataBase& db = SingletonDataBase::Instance();
		if ((accType == DataBase::RealAccount && fromAccount->getSelectedId() > db.size(accType)) ||
				(accType == DataBase::VirtualAccount && fromAccount->getSelectedId() <= db.size(DataBase::RealAccount)))
		{	// We have to change content of toAccount
			if (accType == DataBase::RealAccount)
			{
				accType = DataBase::VirtualAccount;
			}
			else
			{
				accType = DataBase::RealAccount;
			}
			updateComboAccount(toAccount, toAccount->getSelectedId());
		}
	}
	// Ignore change of toAccount
}

// ==============================================================
// ButtonListener
void MoveMoneyDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (addButton == buttonThatWasClicked)
	{
		dateObj& date = dateComp->getDate();

		// Better convert ',' to '.'
		//String valText = valEditor->getText().replaceCharacter(juce_wchar(','),juce_wchar('.'));
		//double val = valText.getDoubleValue();
		//valEditor->setText(String(val,2));
		int val = valEditor->getVal();
		if (0 == val)
		{
		  return; // Do nothing
		}

		DataBase& db = SingletonDataBase::Instance();
		int fromId = fromAccount->getSelectedId()-1;
		if (accType == DataBase::VirtualAccount)
		{
			fromId -= db.size(DataBase::RealAccount);
		}
		int toId = toAccount->getSelectedId()-1;
		Account* fromAcc = db.accountGet(accType, fromId);
		Account* toAcc = db.accountGet(accType, toId);
		if (0 == fromAcc || 0 == toAcc)
		{
			return; // No account selected
		}
		if (fromId == toId)
		{
			AlertWindow::showMessageBox(AlertWindow::InfoIcon,
										TRANS("Same account"),
										TRANS("Money must be moved to a different account"),
										TRANS("OK"));
			return;
		}

		// Add post to fromAccount
		unsigned int transId = db.nextTransactionId();
		Post *post = new Post(-1*val,descEditor->getText(), transId, userEditor->getText());
		post->setDate(date);
		fromAcc->addPost(post);

		// Add post to toAccount
		post = new Post(val,descEditor->getText(), transId, userEditor->getText());
		post->setDate(date);
		toAcc->addPost(post);
		valEditor->setText("0.00");
		db.setDataChanged(true);
	}
	else if (endButton == buttonThatWasClicked)
	{
    	DialogWindow* dw = findParentComponentOfClass<DialogWindow>();

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}

}

// ==============================================================
// TextEditorListener
void MoveMoneyDialog::textEditorTextChanged(TextEditor &editor){}
void MoveMoneyDialog::textEditorReturnKeyPressed(TextEditor &editor){}
void MoveMoneyDialog::textEditorEscapeKeyPressed(TextEditor &editor){}
void MoveMoneyDialog::textEditorFocusLost(TextEditor &editor)
{
	if (&editor == valEditor)
	{
		// Better convert ',' to '.'
		String valText = valEditor->getText().replaceCharacter(juce_wchar(','),juce_wchar('.'));
		double newVal = valText.getDoubleValue();
		valEditor->setText(String(newVal,2));
	}
}

