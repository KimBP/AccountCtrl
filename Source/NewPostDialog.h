/*
 * NewPostDialog.h
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#ifndef NEWPOSTDIALOG_H_
#define NEWPOSTDIALOG_H_

#include "includes.h"
#include "PostSection.h"
#include "DateComp.h"


class NewPostDialog :  public Component
					  ,public ButtonListener
					  ,public PostSectionListener
{

private:
	// Locally owned objects
	TextButton*  addButton;
	TextButton*  endButton;
	PostSection* realSection;
	PostSection* virtSection;
	Label*       balanceLabel;
	DateComp*    dateComp;

	// Real total the single virtual row was last set to. While the virtual
	// row still holds this value it follows the real side automatically.
	int          mirroredRealTotal;
	bool 		 focusGiven;

	static const int dialogWidth = 800;
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	int  getIdealHeight() const;
	void updateBalance();

public:
	NewPostDialog();
	virtual ~NewPostDialog();

	// ==============================================================
	// Component
    void paint (Graphics& g);
    void resized();

	// ==============================================================
	// ButtonListener
    void buttonClicked (Button* buttonThatWasClicked);

	// ==============================================================
	// PostSectionListener
    void newRowDefaults(PostSection* section, int& val, String& user, String& desc);
    void sectionChanged(PostSection* section);
    void sectionResized(PostSection* section);
};

#endif /* NEWPOSTDIALOG_H_ */
