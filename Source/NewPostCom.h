/*
 * NewPostCom.h
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#ifndef NEWPOSTCOM_H_
#define NEWPOSTCOM_H_

#include "includes.h"
#include "Valeur.h"
#include "DataBase.h"
#include "Post.h"
#include "Account.h"
#include "dateObj.h"

class NewPostCom; // Forward declaration

// =========================================================
class NewPostComListener
{
public:
	NewPostComListener(){};
	virtual ~NewPostComListener(){};

	// The amount was committed (focus left the amount field)
	virtual void valChanged(NewPostCom* newPostCom, int val) = 0;
	// The amount text changed, e.g. while typing
	virtual void valEdited(NewPostCom* /*newPostCom*/) {}
	// Ctrl++ / Ctrl+- pressed in the row
	virtual void addRowRequested(NewPostCom* /*newPostCom*/) {}
	virtual void removeRowRequested(NewPostCom* /*newPostCom*/) {}
};
// =========================================================
class NewPostCom :  public Component,
					public ComboBoxListener,
					public TextEditorListener,
					public KeyListener
{

private:
	// Locally owned objects
	ValeurEditor* valEditor;
	TextEditor* descEditor;
	TextEditor* userEditor;
	ComboBox*   accCombo;

    // Externally owned object
	NewPostComListener *newPostComListener;

	DataBase::AccountType accType;
	int val;
	Post* origPost; // The existing post this row edits, if any

public:
	NewPostCom(DataBase::AccountType accType);
	virtual ~NewPostCom();

    void paint (Graphics& g);
    void resized();
    void visibilityChanged();

    void setVal(int val);
    void addListener(NewPostComListener *listener);

    String getUser() const;
    String getDesc() const;
    void setUser(const String& user);
    void setDesc(const String& desc);
    void focusVal(); // Put the keyboard focus in the amount field
    void focusAccount(); // Put the keyboard focus on the account selection

	// ==============================================================
	// ComboBoxListener
	void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

	bool doPost(dateObj& date, unsigned int transId);

	// Fill the row from an existing post, to edit it
	void loadPost(Post* post);
	Post* getOrigPost() const { return origPost; }
	// The row as an edit of the loaded post, or of a new one if none
	DataBase::PostEdit getEdit() const;
	int getVal();

	// ==============================================================
	// TextEditorListener
	void textEditorTextChanged(TextEditor &editor);
	void textEditorReturnKeyPressed(TextEditor &editor);
	void textEditorEscapeKeyPressed(TextEditor &editor);
	void textEditorFocusLost(TextEditor &editor);

	// ==============================================================
	// KeyListener (on the child editors): Ctrl + '+' adds a row, Ctrl +'-' removes current row
	using Component::keyPressed;
	bool keyPressed(const KeyPress& key, Component* originatingComponent);
};

#endif /* NEWPOSTCOM_H_ */
