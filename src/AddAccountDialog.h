/*
 * AddAccountDialog.h
 *
 *  Created on: 01/11/2010
 *      Author: kbp
 */

#ifndef ADDACCOUNTDIALOG_H_
#define ADDACCOUNTDIALOG_H_

#include "includes.h"
#include "DataBase.h"

class AddAccountDialog : public Component,
						 public ButtonListener
{
private:
	DataBase* db;
	TextButton *applyButton;
	TextButton *cancelButton;
	TextEditor *accNameEditor;
	ComboBox *typeCombo;
	bool focusGiven;

public:
	AddAccountDialog(DataBase* db, DataBase::AccountType selected = DataBase::VirtualAccount);
	virtual ~AddAccountDialog();

	// =================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

};

#endif /* ADDACCOUNTDIALOG_H_ */
