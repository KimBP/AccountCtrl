/*
 * NewPostCom.h
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#ifndef NEWPOSTDIALOG_H_
#define NEWPOSTDIALOG_H_

#include "includes.h"
#include "DataBase.h"
#include "NewPostCom.h"
#include "DateComp.h"


class NewPostDialog :  public Component,
					   public ButtonListener,
					   public NewPostComListener
{

private:
	TextButton* addButton;
	TextButton* endButton;
	NewPostCom* realPost;
	NewPostCom* virtPost;
	DataBase*   db;
	DateComp*   dateComp;
	bool		firstTimeRealValChanged;
	bool 		focusGiven;

public:
	NewPostDialog(DataBase *db);
	virtual ~NewPostDialog();


	// ==============================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();
	// ==============================================================
	// ComboBoxListener
	//void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

	// ==============================================================
	// NewPostComListener
    void valChanged (NewPostCom* newPostCom, double val);
};

#endif /* NEWPOSTDIALOG_H_ */
