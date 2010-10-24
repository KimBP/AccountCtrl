/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"



//==============================================================================
MainComponent::MainComponent (DataBase& db)
    : quitButton (0),
      //groupAccountsMbr (0),
      addButtonMbr (0),
      backupButtonMbr (0),
      comboAccountMbr (0),
      groupVirtAccountsMbr (0),
      accountViewMbr(0),
      db(db),
      accountOverviewMbr(0)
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
    comboAccountMbr->setTextWhenNothingSelected (db.accountGet(DataBase::VirtualAccount,0)->nameGet());
    comboAccountMbr->setTextWhenNoChoicesAvailable (T("(no choices)"));
    for(int i=0; i<db.size(DataBase::RealAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::RealAccount,i)->nameGet(),i+1);
    }
    for(int i=0; i<db.size(DataBase::VirtualAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::VirtualAccount,i)->nameGet(),i+1+db.size(DataBase::RealAccount));
    }

    comboAccountMbr->addListener (this);

//    addAndMakeVisible (groupAccountsMbr = new GroupComponent (T("groupAccounts"),
//                                                              T("Accounts")));

    addAndMakeVisible (groupVirtAccountsMbr = new GroupComponent (T("groupVirtAccounts"),
                                                                  T("Virtual Accounts")));

    accountViewMbr = new AccountView (this, db.accountGet(DataBase::VirtualAccount,0),300,50,10,40);

    addAndMakeVisible(accountOverviewMbr = new AccountOverview(this, &db, DataBase::RealAccount, 16, 16, 256, 175));

    setSize (1000, 800);
}

MainComponent::~MainComponent()
{
    deleteAndZero (quitButton);
   // deleteAndZero (groupAccountsMbr);
    deleteAndZero (addButtonMbr);
    deleteAndZero (backupButtonMbr);
    deleteAndZero (comboAccountMbr);
    deleteAndZero (groupVirtAccountsMbr);
    deleteAndZero (accountViewMbr);
    deleteAndZero (accountOverviewMbr);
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
    //groupAccountsMbr->setBounds (16, 16, 256, 175);
    groupVirtAccountsMbr->setBounds (16, 200, 248, 150);
    comboAccountMbr->setBounds (300, 20, 200, 24);
    accountViewMbr->resized();
    accountOverviewMbr->setBounds (16, 16, 256, 175);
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
    	if (id > db.size(DataBase::RealAccount))
    	{ // It's a virtual account
          id = id - db.size(DataBase::RealAccount)-1;
          accountViewMbr = new AccountView (this, db.accountGet(DataBase::VirtualAccount,id),300,50,10,40);
    	}
    	else
    	{
    		id -= 1; // To get index starting from 0
            accountViewMbr = new AccountView (this, db.accountGet(DataBase::RealAccount,id),300,50,10,40);
    	}
    	resized();
    }
}




