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


class NewPostDialog :  public Component
					  ,public ButtonListener
					  ,public NewPostComListener
					  //,public KeyListener
{

private:
	// Locally owned objects
	TextButton* addButton;
	TextButton* endButton;
	NewPostCom* realPost;
	NewPostCom* virtPost;
	DateComp*   dateComp;

	// Externally owned objects
	DataBase*   db;

	bool		firstTimeRealValChanged;
	bool 		focusGiven;
	bool        tabKeyPressed;
	bool        shiftKeyPressed;

public:
	NewPostDialog(DataBase *db);
	virtual ~NewPostDialog();


    void focusBackwards();

	// ==============================================================
	// Component
	void focusGained(FocusChangeType cause);
    void paint (Graphics& g);
    void resized();
    void visibilityChanged();
    bool keyStateChanged (bool isKeyDown);
    void modifierKeysChanged(const ModifierKeys& modifiers);

	// ==============================================================
	// ComboBoxListener
	//void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

	// ==============================================================
	// NewPostComListener
    void valChanged (NewPostCom* newPostCom, int val);

};

#endif /* NEWPOSTDIALOG_H_ */
