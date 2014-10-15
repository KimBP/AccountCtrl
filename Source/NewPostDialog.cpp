/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "NewPostDialog.h"
#include "DataBase.h"



NewPostDialog::NewPostDialog()
  : addButton(0)
  , endButton(0)
  , realPost(0)
  , virtPost(0)
  , dateComp(0)
  , firstTimeRealValChanged(true)
  , focusGiven(false)
  , tabKeyPressed(false)
  , shiftKeyPressed(false)
{
	addAndMakeVisible(addButton = new TextButton(TRANS("Add"),T("addButton")));
	addButton->addListener(this);
	//addButton->setExplicitFocusOrder(1);
	//addButton->setWantsKeyboardFocus(true);

	addAndMakeVisible(endButton = new TextButton(TRANS("End"),T("endButton")));
	endButton->addListener(this);
    //endButton->setExplicitFocusOrder(99);
    //endButton->setWantsKeyboardFocus(true);

	addAndMakeVisible(realPost = new NewPostCom(DataBase::RealAccount));
	realPost->addListener(this);
	//realPost->setExplicitFocusOrder(40);
	//realPost->setWantsKeyboardFocus(true);

	addAndMakeVisible(virtPost = new NewPostCom(DataBase::VirtualAccount));
	virtPost->addListener(this);
	//virtPost->setExplicitFocusOrder(60);
	//virtPost->setWantsKeyboardFocus(true);

	addAndMakeVisible(dateComp = new DateComp());

	centreWithSize(800,200);
	setVisible(true);
	setAlwaysOnTop(true);
	//setFocusContainer(true);
	//moveKeyboardFocusToSibling(true);
	//setWantsKeyboardFocus(true);
	//addButton->grabKeyboardFocus();

	//addKeyListener(this);
}

NewPostDialog::~NewPostDialog() {
	 // removeKeyListener(this);
	  deleteAndZero(addButton);
	  deleteAndZero(endButton);
	  deleteAndZero(realPost);
	  deleteAndZero(virtPost);
	  deleteAndZero(dateComp);
}

void NewPostDialog::focusBackwards()
{

}


// ==============================================================
// Component
void NewPostDialog::focusGained(FocusChangeType cause)
{
}

void NewPostDialog::visibilityChanged()
{
	if (isVisible())
	{

	}
	else
	{
	}
}
void NewPostDialog::paint (Graphics& g)
{
	if (!focusGiven)
	{
		grabKeyboardFocus();
		focusGiven = true;
	}
}

void NewPostDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

	addButton->setBounds(getWidth()-2*buttonWidth-2*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	endButton->setBounds(getWidth()-1*buttonWidth-1*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
	dateComp->setBounds (0,getHeight()-boundary-buttonHeight, getWidth()-3*boundary-2*buttonWidth, buttonHeight);
	realPost->setBounds (0,0,getWidth(),buttonHeight);
	virtPost->setBounds (0,2*boundary+buttonHeight,getWidth(),buttonHeight);
}

bool NewPostDialog::keyStateChanged (bool isKeyDown)
{
	tabKeyPressed = false;
	if (isKeyDown)
	{
		if (KeyPress::isKeyCurrentlyDown(KeyPress::tabKey))
		{
			tabKeyPressed = true;
			if (shiftKeyPressed)
			{
				focusBackwards();
				shiftKeyPressed = false;
				tabKeyPressed = false;
				return true;
			}
		}
	}
	return false; // Indicate some else must handle the key
}

void NewPostDialog::modifierKeysChanged(const ModifierKeys& modifiers)
{
	shiftKeyPressed = false;
	if (modifiers.isShiftDown())
	{
		shiftKeyPressed = true;
		if ( tabKeyPressed)
		{
//			focusBackwards();
		}
	}
}

// ==============================================================
// ButtonListener
void NewPostDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (addButton == buttonThatWasClicked)
	{
		if (realPost->getVal() != virtPost->getVal())
		{


		}
		dateObj& date = dateComp->getDate();
		unsigned int transId = SingletonDataBase::Instance().nextTransactionId();
		realPost->doPost(date, transId);
		virtPost->doPost(date, transId);
		firstTimeRealValChanged = true;
	}
	else if (endButton == buttonThatWasClicked)
	{
    	DialogWindow* dw = findParentComponentOfClass ((DialogWindow*) 0);

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}
}

// ==============================================================
// NewPostComListener
void NewPostDialog::valChanged (NewPostCom* newPostCom, int val)
{
	if (newPostCom == realPost)
	{
		if (firstTimeRealValChanged && val != 0)
		{
			virtPost->setVal(val);
			firstTimeRealValChanged = false;
		}
	}
}


