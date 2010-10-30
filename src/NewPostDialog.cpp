/*
 * NewPostCom.cpp
 *
 *  Created on: 29/10/2010
 *      Author: kbp
 */

#include "NewPostDialog.h"


NewPostDialog::NewPostDialog(DataBase *db)
  : db(db)
  , addButton(0)
  , endButton(0)
  , realPost(0)
  , virtPost(0)
{
	addAndMakeVisible(addButton = new TextButton(T("Add"),T("addButton")));
	addButton->addButtonListener(this);
	addAndMakeVisible(endButton = new TextButton(T("End"),T("endButton")));
	endButton->addButtonListener(this);

	addAndMakeVisible(realPost = new NewPostCom(db,DataBase::RealAccount));
	realPost->addListener(this);
	addAndMakeVisible(virtPost = new NewPostCom(db,DataBase::VirtualAccount));
	virtPost->addListener(this);

	centreWithSize(500,200);
	setVisible(true);
	setAlwaysOnTop(true);
	setFocusContainer(true);
}

NewPostDialog::~NewPostDialog() {
	  deleteAndZero(addButton);
	  deleteAndZero(endButton);
	  deleteAndZero(realPost);
	  deleteAndZero(virtPost);
}

void NewPostDialog::paint (Graphics& g)
{
}

void NewPostDialog::resized()
{
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int boundary = 10;

  addButton->setBounds(getWidth()-2*buttonWidth-2*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
  endButton->setBounds(getWidth()-1*buttonWidth-1*boundary ,getHeight()-boundary-buttonHeight, buttonWidth,buttonHeight);
  realPost->setBounds(boundary,boundary,getWidth()-2*boundary,buttonHeight);
  virtPost->setBounds(boundary,2*boundary+buttonHeight,getWidth()-2*boundary,buttonHeight);
}

// ==============================================================
// ComboBoxListener
/*void NewPostCom::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{

}
*/
// ==============================================================
// ButtonListener
void NewPostDialog::buttonClicked (Button* buttonThatWasClicked)
{
	if (addButton == buttonThatWasClicked)
	{
		realPost->doPost();
		virtPost->doPost();
		DBG(T("Add button clicked"));
	}
	else if (endButton == buttonThatWasClicked)
	{
		DBG(T("End button clicked"));
    	DialogWindow* dw = findParentComponentOfClass ((DialogWindow*) 0);

        if (dw != 0)
        {
			dw->exitModalState (1234);
        }
	}

}

// ==============================================================
// NewPostComListener
void NewPostDialog::valChanged (NewPostCom* newPostCom, double val)
{
	if (newPostCom == realPost)
	{
		virtPost->setVal(val);
	}
}
