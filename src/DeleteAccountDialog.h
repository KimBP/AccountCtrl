/*
 * DeleteAccountDialog.h
 *
 *  Created on: 04/11/2010
 *      Author: kbp
 */

#ifndef DELETEACCOUNTDIALOG_H_
#define DELETEACCOUNTDIALOG_H_

#include "includes.h"
#include "DataBase.h"

class DeleteAccountDialog : public Component,
							public ComboBoxListener,
    				        public ButtonListener
{
private:
	DataBase* db;
	TextButton* okButton;
	TextButton* cancelButton;
	ToggleButton* acceptNonEmptyToggle;
	ComboBox* typeCombo;
	ComboBox* accountCombo;
	bool focusGiven;

public:
	DeleteAccountDialog(DataBase* db,
						DataBase::AccountType selected = DataBase::VirtualAccount,
						bool acceptNonEmpty=false);
	virtual ~DeleteAccountDialog();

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

#endif /* DELETEACCOUNTDIALOG_H_ */
