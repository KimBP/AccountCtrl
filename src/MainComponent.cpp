/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"



//==============================================================================
MainComponent::MainComponent (DataBase& db)
    : quitButton (0),
      groupAccountsMbr (0),
      addButtonMbr (0),
      backupButtonMbr (0),
      comboAccountMbr (0),
      groupVirtAccountsMbr (0),
      accountViewMbr(0),
      db(db)
{
    addAndMakeVisible (quitButton = new TextButton (String::empty));
    quitButton->setButtonText (T("Quit"));
    quitButton->addButtonListener (this);

    addAndMakeVisible (addButtonMbr = new TextButton (T("addButton")));
    addButtonMbr->setButtonText (T("Add"));
    addButtonMbr->addButtonListener (this);

    addAndMakeVisible (backupButtonMbr = new TextButton (T("backupButton")));
    backupButtonMbr->setButtonText (T("Backup"));
    backupButtonMbr->addButtonListener (this);

    addAndMakeVisible (comboAccountMbr = new ComboBox (T("comboAccount")));
    comboAccountMbr->setEditableText (false);
    comboAccountMbr->setJustificationType (Justification::centredLeft);
    comboAccountMbr->setTextWhenNothingSelected (db.virtAccountGet(0)->nameGet());
    comboAccountMbr->setTextWhenNoChoicesAvailable (T("(no choices)"));
    for(int i=0; i<db.realCntGet();i++)
    {
    	comboAccountMbr->addItem (db.realAccountGet(i)->nameGet(),i+1);
    }
    for(int i=0; i<db.virtCntGet();i++)
    {
    	comboAccountMbr->addItem (db.virtAccountGet(i)->nameGet(),i+1+db.realCntGet());
    }

    comboAccountMbr->addListener (this);

    addAndMakeVisible (groupAccountsMbr = new GroupComponent (T("groupAccounts"),
                                                              T("Accounts")));

    addAndMakeVisible (groupVirtAccountsMbr = new GroupComponent (T("groupVirtAccounts"),
                                                                  T("Virtual Accounts")));

    accountViewMbr = new AccountView (this, db.virtAccountGet(0),300,50,10,40);

    setSize (1000, 800);
}

MainComponent::~MainComponent()
{
    deleteAndZero (quitButton);
    deleteAndZero (groupAccountsMbr);
    deleteAndZero (addButtonMbr);
    deleteAndZero (backupButtonMbr);
    deleteAndZero (comboAccountMbr);
    deleteAndZero (groupVirtAccountsMbr);
    deleteAndZero (accountViewMbr);
}

//==============================================================================
void MainComponent::paint (Graphics& g)
{
    g.fillAll (Colour (0xffc1d0ff));
}

void MainComponent::resized()
{
    quitButton->setBounds (getWidth() - 88, getHeight() - 36, 86, 32);
    addButtonMbr->setBounds (getWidth() - 265, getHeight() - 36, 86, 32);
    backupButtonMbr->setBounds (getWidth() - 177, getHeight() - 36, 86, 32);
    groupAccountsMbr->setBounds (16, 16, 256, 175);
    groupVirtAccountsMbr->setBounds (16, 200, 248, 150);
    comboAccountMbr->setBounds (300, 20, 200, 24);
    accountViewMbr->resized();
}

void MainComponent::buttonClicked (Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked == quitButton)
    {
        JUCEApplication::quit();
    }
    else if (buttonThatWasClicked == addButtonMbr)
    {
    	repaint();
    }
    else if (buttonThatWasClicked == backupButtonMbr)
    {
    }
}

void MainComponent::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
    if (comboBoxThatHasChanged == comboAccountMbr)
    {
    	delete accountViewMbr;

    	int id = comboAccountMbr->getSelectedId();
    	if (id > db.realCntGet())
    	{ // It's a virtual account
          id = id - db.realCntGet()-1;
          accountViewMbr = new AccountView (this, db.virtAccountGet(id),300,50,10,40);
    	}
    	else
    	{
    		id -= 1; // To get index starting from 0
            accountViewMbr = new AccountView (this, db.realAccountGet(id),300,50,10,40);
    	}
    	resized();
    }
}




