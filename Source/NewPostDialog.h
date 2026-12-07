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
	// Id of the transaction being edited; 0 when adding new posts
	unsigned int editTransId;

	static const int dialogWidth = 800;
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	int  getIdealHeight() const;
	void updateBalance();
	bool confirmBalance(); // Asks whether to go on if real and virtual differ
	void closeDialog();

public:
	// With a transaction id the dialog edits that transaction: its posts
	// are loaded, and 'Save' replaces them with the rows
	explicit NewPostDialog(unsigned int editTransId = 0);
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
