/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "NewPostCom.h"


NewPostCom::NewPostCom(DataBase *db,DataBase::AccountType accType)
  : db(db)
  , valEditor(0)
  , descEditor(0)
  , accCombo(0)
  , accType(accType)
  , newPostComListener(0)
  , userEditor(0)
  , val(0)
{
	addAndMakeVisible(valEditor = new ValeurEditor(T("valEditor")));
	valEditor->setMultiLine(false);
	valEditor->setVal(val);
	//valEditor->setText(String(val,2));
	//valEditor->setSelectAllWhenFocused(true);
	//valEditor->setInputRestrictions(0,String("0123456789.-,"));
	valEditor->addListener(this);
    //valEditor->setExplicitFocusOrder(getExplicitFocusOrder()+9);
    //valEditor->setWantsKeyboardFocus(true);

	addAndMakeVisible(descEditor = new TextEditor(T("descEditor")));
	descEditor->setMultiLine(false);
	descEditor->setText(TRANS("Enter your text here"));
	descEditor->setSelectAllWhenFocused(true);
	//descEditor->setExplicitFocusOrder(getExplicitFocusOrder()+8);
	//descEditor->setWantsKeyboardFocus(true);

	addAndMakeVisible(userEditor = new TextEditor(T("userEditor")));
	userEditor->setMultiLine(false);
	userEditor->setText(TRANS("User"));
	userEditor->setSelectAllWhenFocused(true);

    addAndMakeVisible(accCombo = new ComboBox(T("accCombo")));
	for(int i=0; i < db->size(accType);i++)
	{
		accCombo->addItem(db->accountGet(accType,i)->nameGet(),i+1);
	}
	accCombo->setSelectedId(1);
    accCombo->setWantsKeyboardFocus(true);

	setVisible(true);
	setAlwaysOnTop(true);
}

NewPostCom::~NewPostCom() {
	  deleteAndZero(valEditor);
	  deleteAndZero(descEditor);
	  deleteAndZero(accCombo);
}

void NewPostCom::paint (Graphics& g)
{
}

void NewPostCom::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;
	static const int valWidth = 80;
    static const int accComboWidth = 160;
    static const int userWidth = 60;

    int descWidth = getWidth() - 5*boundary-accComboWidth-valWidth-userWidth;
    int pos = boundary;
    accCombo->setBounds(pos,0, accComboWidth,buttonHeight);
    pos += boundary + accComboWidth;
    userEditor->setBounds(pos,0, userWidth, buttonHeight);
    pos += boundary + userWidth;
    descEditor->setBounds(pos,0, descWidth, buttonHeight);
    pos += boundary + descWidth;
    valEditor->setBounds(pos,0, valWidth, buttonHeight);
}

void NewPostCom::visibilityChanged()
{
	if (isVisible())
	{
		grabKeyboardFocus();
	}
}

void NewPostCom::addListener(NewPostComListener *listener)
{
	newPostComListener=listener;
}

void NewPostCom::setVal(int val)
{
	valEditor->setVal(val);
//	valEditor->setText(Valeur(val).asString(),true);
}

bool NewPostCom::doPost(dateObj& date)
{
	int val = valEditor->getVal();
//	int val = stringToValeur(valEditor.getText());
//	double val = valEditor->getText().getDoubleValue();
	if (0 == val)
	{
	  return false;
	}
	Post *post = new Post(val,descEditor->getText(), userEditor->getText());
	post->setDate(date);
	db->accountGet(accType, accCombo->getSelectedId()-1)->addPost(post);

	valEditor->setVal(0);
//	valEditor->setText("0.00");
	db->setDataChanged(true);
	return true;
}

// ==============================================================
// ComboBoxListener
void NewPostCom::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	// Do nothing
}

// ==============================================================
// TextEditorListener
void NewPostCom::textEditorTextChanged(TextEditor &editor){}
void NewPostCom::textEditorReturnKeyPressed(TextEditor &editor){}
void NewPostCom::textEditorEscapeKeyPressed(TextEditor &editor){}
void NewPostCom::textEditorFocusLost(TextEditor &editor)
{
	if (&editor == valEditor)
	{
		// Better convert ',' to '.'
		//String valText = valEditor->getText().replaceCharacter(juce_wchar(','),juce_wchar('.'));
		//ouble newVal = valText.getDoubleValue();

		int newVal = valEditor->getVal();
		valEditor->setVal(newVal);
		//valEditor->setText(String(newVal,2));
		if (newVal != val)
		{
			val = newVal;
			if (newPostComListener != 0 )
			{
				newPostComListener->valChanged(this,val);
			}
		}
	}
}


