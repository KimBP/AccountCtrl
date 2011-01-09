/*
 * DeleteAccountDialog.h
 *
 *  Created on: 04/11/2010
 *      Author: kbp
 */

#ifndef RENAMEACCOUNTDIALOG_H_
#define RENAMEACCOUNTDIALOG_H_

#include "includes.h"
#include "DataBase.h"

class RenameAccountDialog : public Component,
							public ComboBoxListener,
    				        public ButtonListener
{
private:
	DataBase* db;
	TextButton* okButton;
	TextButton* cancelButton;
	ComboBox* typeCombo;
	ComboBox* accountCombo;
	TextEditor* newAccountName;
	bool focusGiven;

public:
	RenameAccountDialog(DataBase* db,
						DataBase::AccountType selected = DataBase::VirtualAccount);
	virtual ~RenameAccountDialog();

	// =================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

    // =========================================================
    // ComboBoxListener
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

    void updateAccountCombo();
};

#endif /* RENAMEACCOUNTDIALOG_H_ */
