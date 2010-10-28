/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"



//==============================================================================
MainComponent::MainComponent (MainWindow* mainWindow, DataBase& db)
    : quitButton (0),
      addButtonMbr (0),
      backupButtonMbr (0),
      comboAccountMbr (0),
      accountViewMbr(0),
      db(db),
      accountOverviewMbr(0),
      virtAccountOverviewMbr(0),
      unboundGroupMbr(0),
      mainWindow(mainWindow)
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

    addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,0)));

    addAndMakeVisible(accountOverviewMbr = new AccountOverview(&db, DataBase::RealAccount));
    addAndMakeVisible(virtAccountOverviewMbr = new AccountOverview(&db, DataBase::VirtualAccount));

    addAndMakeVisible(unboundGroupMbr = new UnboundGroup(T("Unbound")));
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));

    setSize (700, 400);
}

MainComponent::~MainComponent()
{
    deleteAndZero (quitButton);
    deleteAndZero (addButtonMbr);
    deleteAndZero (backupButtonMbr);
    deleteAndZero (comboAccountMbr);
    deleteAndZero (accountViewMbr);
    deleteAndZero (accountOverviewMbr);
    deleteAndZero (virtAccountOverviewMbr);
    deleteAndZero (unboundGroupMbr);
}

//==============================================================================
void MainComponent::paint (Graphics& g)
{
    g.fillAll (Colour (0xffc1d0ff));
}

void MainComponent::resized()
{
    quitButton->setBounds (getWidth() - boundary-buttonWidth, getHeight() - boundary - buttonHeight, buttonWidth, buttonHeight);
    backupButtonMbr->setBounds (getWidth() - 2*(buttonWidth+boundary), getHeight() - boundary- buttonHeight, buttonWidth, buttonHeight);
    addButtonMbr->setBounds (getWidth() - 3*(buttonWidth+boundary), getHeight() - boundary- buttonHeight, buttonWidth, buttonHeight);

    comboAccountMbr->setBounds (boundary*2 + overViewWidth, boundary, comboWidth , buttonHeight);

    accountViewMbr->setBounds(2*boundary+overViewWidth,
							  2*boundary+buttonHeight,
							  getWidth()-3*boundary-overViewWidth,
							  getHeight() -4*boundary-2*buttonHeight);

    int overViewHeight = (getHeight() - 4*boundary - unboundHeigth)/2;
    accountOverviewMbr->setBounds (boundary, boundary, overViewWidth, overViewHeight);
    virtAccountOverviewMbr->setBounds (boundary, boundary*2+overViewHeight, overViewWidth, overViewHeight);
    unboundGroupMbr->setBounds(boundary, overViewHeight*2+3*boundary, overViewWidth, unboundHeigth);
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
    	deleteAndZero(accountViewMbr);
    	//delete accountViewMbr;

    	int id = comboAccountMbr->getSelectedId();
    	if (id > db.size(DataBase::RealAccount))
    	{ // It's a virtual account
          id = id - db.size(DataBase::RealAccount)-1;
          addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,id)));
    	}
    	else
    	{
    		id -= 1; // To get index starting from 0
          addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::RealAccount,id)));
    	}
    	resized();
    }
}


//==============================================================================
const StringArray MainComponent::getMenuBarNames()
{
    const tchar* const names[] = { T("File"), T("Edit"), T("Help"), 0 };

    return StringArray ((const tchar**) names);

}

const PopupMenu MainComponent::getMenuForIndex(int menuIndex, const String& menuName)
{
    ApplicationCommandManager* const commandManager = mainWindow->commandManager;

    PopupMenu menu;

    switch (menuIndex)
    {
		case 0:
		{
			menu.addCommandItem (commandManager, showOpen);
			menu.addCommandItem (commandManager, showSave);

			menu.addSeparator();
			menu.addCommandItem (commandManager, StandardApplicationCommandIDs::quit);
			break;
		}
		case 1:
		{
			menu.addCommandItem (commandManager, showAddPost);

			break;
		}
		case 2:
		{
			menu.addCommandItem (commandManager, showHelp);
			menu.addCommandItem (commandManager, showAbout);

			break;
		}
		default:
			DBG(T("Error in main menu"));
			break;
    }
    return menu;
}

void MainComponent::menuItemSelected(int menuItemID, int topLevelMenuIndex)
{
	String text = T("menuItemSelected: ")+String(menuItemID);

	text += T("Toplevel : ")+ String(topLevelMenuIndex);
	DBG(text);
    // all our menu items are invoked automatically as commands, so no need to do
    // anything in this callback
}


//==============================================================================
ApplicationCommandTarget* MainComponent::getNextCommandTarget()
{
    // this will return the next parent component that is an ApplicationCommandTarget (in this
    // case, there probably isn't one, but it's best to use this method in your own apps).
    return findFirstTargetParentComponent();
}

void MainComponent::getAllCommands(Array<CommandID>& commands)
{
    const CommandID ids[] = { 	showOpen,
								showSave,
								showAddPost,
								showHelp,
								showAbout    };

    DBG(T("getNextCommandTarget called"));
    commands.addArray (ids, numElementsInArray (ids));

}
void MainComponent::getCommandInfo(CommandID commandID, ApplicationCommandInfo & result)
{
    const String generalCategory (T("General"));

    DBG(T("getCommandInfo called ")+String(commandID));
    switch (commandID)
    {
    case showOpen:
        result.setInfo (T("Open file"), T("Open file to read AccountCtrl data from"), generalCategory, 0);
        result.addDefaultKeypress (T('O'), ModifierKeys::commandModifier);
        break;

    case showSave:
        result.setInfo (T("Save file"), T("Save current AccountCtrl data"), generalCategory, 0);
        result.addDefaultKeypress (T('S'), ModifierKeys::commandModifier);
        break;

    case showAddPost:
        result.setInfo (T("Add post"), T("Add new posts"), generalCategory, 0);
        result.addDefaultKeypress (T('A'), ModifierKeys::commandModifier);
        break;

    case showHelp:
        result.setInfo (T("Help"), T("Show Help"), generalCategory, 0);
        result.addDefaultKeypress (T('H'), ModifierKeys::commandModifier);
        break;

    case showAbout:
        result.setInfo (T("About"), T("Show Credits"), generalCategory, 0);
        result.addDefaultKeypress (T('C'), ModifierKeys::commandModifier);
        break;

    default:
    	break;
    }
}

bool MainComponent::perform(const InvocationInfo& info)
{
    DBG(T("perform called ")+String(info.commandID));
    switch (info.commandID)
    {
    case showOpen:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showSave:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showAddPost:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showHelp:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showAbout:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;

    default:
        return false;
    };

    return true;
}


//==============================================================================
ComponentBoundsConstrainer *const MainComponent::getConstrains()
{
	constrains.setMinimumSize(overViewWidth + comboWidth +8*boundary, 8*boundary+8*buttonHeight );
	return &constrains;
}



