/*
 * MoveMoneyDialog.h
 *
 *  Created on: 2/12/2010
 *      Author: kbp
 */

#ifndef MOVEMONEYDIALOG_H_
#define MOVEMONEYDIALOG_H_

#include "includes.h"
#include "Valeur.h"
#include "DataBase.h"
#include "DateComp.h"


class MoveMoneyDialog :  public Component,
					     public ButtonListener,
					     public ComboBoxListener,
					     public TextEditorListener
{
private:
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;
	static const int valWidth = 80;
    static const int comboWidth = 160;
    static const int userWidth = 60;

private:
    // Locally owned components
    TextButton* addButton;
	TextButton* endButton;
	DateComp*   dateComp;
	ComboBox*   fromAccount;
	ComboBox*   toAccount;
    Label* fromLabel;
    Label* toLabel;
	TextEditor* descEditor;
	TextEditor* userEditor;
	ValeurEditor* valEditor;

	// Externally owned components
	DataBase*   db;

	DataBase::AccountType accType;
	bool		focusGiven;

public:
	MoveMoneyDialog(DataBase *db);
	virtual ~MoveMoneyDialog();

	void updateComboAccount(ComboBox* combo, int selectedId=0);

	// ==============================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();
	// ==============================================================
	// ComboBoxListener
	void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);


	// ==============================================================
	// TextEditorListener
	void textEditorTextChanged(TextEditor &editor);
	void textEditorReturnKeyPressed(TextEditor &editor);
	void textEditorEscapeKeyPressed(TextEditor &editor);
	void textEditorFocusLost(TextEditor &editor);

};

#endif /* MOVEMONEYDIALOG_H_ */
