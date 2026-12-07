/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "NewPostCom.h"


NewPostCom::NewPostCom(DataBase::AccountType accType)
  : valEditor(0)
  , descEditor(0)
  , accCombo(0)
  , accType(accType)
  , newPostComListener(0)
  , userEditor(0)
  , val(0)
  , origPost(0)
{
	addAndMakeVisible(valEditor = new ValeurEditor("valEditor"));
	valEditor->setMultiLine(false);
	valEditor->setVal(val);
	valEditor->addListener(this);
    //valEditor->setExplicitFocusOrder(getExplicitFocusOrder()+9);
    //valEditor->setWantsKeyboardFocus(true);

	addAndMakeVisible(descEditor = new TextEditor("descEditor"));
	descEditor->setMultiLine(false);
	descEditor->setText(TRANS("Enter your text here"));
	descEditor->setSelectAllWhenFocused(true);
	//descEditor->setExplicitFocusOrder(getExplicitFocusOrder()+8);
	//descEditor->setWantsKeyboardFocus(true);

	addAndMakeVisible(userEditor = new TextEditor("userEditor"));
	userEditor->setMultiLine(false);
	userEditor->setText(TRANS("User"));
	userEditor->setSelectAllWhenFocused(true);

    addAndMakeVisible(accCombo = new ComboBox("accCombo"));
    DataBase& db = SingletonDataBase::Instance();
	for(int i=0; i < db.size(accType);i++)
	{
		accCombo->addItem(db.accountGet(accType,i)->nameGet(),i+1);
	}
	accCombo->setSelectedId(1);
    accCombo->setWantsKeyboardFocus(true);

    valEditor->addKeyListener(this);
    descEditor->addKeyListener(this);
    userEditor->addKeyListener(this);
    accCombo->addKeyListener(this);

	setVisible(true);
	setAlwaysOnTop(true);
}

NewPostCom::~NewPostCom() {
	  valEditor->removeKeyListener(this);
	  descEditor->removeKeyListener(this);
	  userEditor->removeKeyListener(this);
	  accCombo->removeKeyListener(this);
	  deleteAndZero(valEditor);
	  deleteAndZero(descEditor);
	  deleteAndZero(accCombo);
	  deleteAndZero(userEditor);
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
}

int NewPostCom::getVal()
{
	return valEditor->getVal();
}

String NewPostCom::getUser() const { return userEditor->getText(); }
String NewPostCom::getDesc() const { return descEditor->getText(); }
void NewPostCom::setUser(const String& user) { userEditor->setText(user, false); }
void NewPostCom::setDesc(const String& desc) { descEditor->setText(desc, false); }

void NewPostCom::focusVal()
{
	valEditor->grabKeyboardFocus();
}

void NewPostCom::focusAccount()
{
	accCombo->grabKeyboardFocus();
}

bool NewPostCom::doPost(dateObj& date, unsigned int transId)
{
	DataBase& db = SingletonDataBase::Instance();
	Account* pAcc = db.accountGet(accType, accCombo->getSelectedId()-1);
	int val = valEditor->getVal();
	if (0 == val || 0 == pAcc)
	{
	  return false; // Nothing to post, or no account selected
	}
	Post *post = new Post(val,descEditor->getText(), transId, userEditor->getText());
	post->setDate(date);
	pAcc->addPost(post);

	valEditor->setVal(0);
	db.setDataChanged(true);
	return true;
}

void NewPostCom::loadPost(Post* post)
{
	origPost = post;
	DataBase& db = SingletonDataBase::Instance();
	for (int i = 0; i < db.size(accType); i++)
	{
		if (db.accountGet(accType, i) == &post->getAccount())
		{
			accCombo->setSelectedId(i + 1, dontSendNotification);
			break;
		}
	}
	userEditor->setText(post->getUser(), false);
	descEditor->setText(post->getDesc(), false);
	val = post->getValue();
	valEditor->setVal(val);
}

DataBase::PostEdit NewPostCom::getEdit() const
{
	DataBase::PostEdit edit;
	edit.accType = accType;
	edit.post    = origPost;
	edit.account = SingletonDataBase::Instance().accountGet(accType, accCombo->getSelectedId()-1);
	edit.value   = valEditor->getVal();
	edit.user    = userEditor->getText();
	edit.desc    = descEditor->getText();
	return edit;
}

// ==============================================================
// ComboBoxListener
void NewPostCom::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
	// Do nothing
}

// ==============================================================
// TextEditorListener
void NewPostCom::textEditorTextChanged(TextEditor &editor){
	if (&editor == valEditor && newPostComListener != 0)
	{
		newPostComListener->valEdited(this);
	}
}
void NewPostCom::textEditorReturnKeyPressed(TextEditor &editor){
	DBG("In textEditorReturnKeyPressed");
}
void NewPostCom::textEditorEscapeKeyPressed(TextEditor &editor){
	DBG("In textEditorEscapeKeyPressed");
}
void NewPostCom::textEditorFocusLost(TextEditor &editor)
{
	DBG("In textEditorFocusLost");
	if (&editor == valEditor)
	{
		int newVal = valEditor->getVal();
		valEditor->setVal(newVal);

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

// ==============================================================
// KeyListener
bool NewPostCom::keyPressed(const KeyPress& key, Component* /*originatingComponent*/)
{
	if (newPostComListener == 0 || ! key.getModifiers().isCtrlDown())
		return false;

	const int code = key.getKeyCode();
	if (code == '+' || code == '=' || code == KeyPress::numberPadAdd)
	{
		newPostComListener->addRowRequested(this);
		return true;
	}
	if (code == '-' || code == KeyPress::numberPadSubtract)
	{
		newPostComListener->removeRowRequested(this);
		return true;
	}
	return false;
}
