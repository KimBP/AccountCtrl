/*
 * NewPostCom.h
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#ifndef APPLYBUDGETDIALOG_H_
#define APPLYBUDGETDIALOG_H_

#include "includes.h"
#include "DataBase.h"
#include "DateComp.h"
#include "Options.h"

class ApplyBudgetDialog :  public Component,
					       public ButtonListener
{

private:
	TextButton* okButton;
	TextButton* cancelButton;
	ComboBox*   monthCombo;
	bool 		focusGiven;
	DataBase*   db_;
	Options& 	options;

public:
	ApplyBudgetDialog(DataBase *db, Options& options);
	virtual ~ApplyBudgetDialog();


	// ==============================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

};

#endif /* APPLYBUDGETDIALOG_H_ */
