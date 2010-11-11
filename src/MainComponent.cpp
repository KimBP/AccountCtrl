/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"
#include "NewPostDialog.h"
#include "AddAccountDialog.h"
#include "DeleteAccountDialog.h"



//==============================================================================
MainComponent::MainComponent (MainWindow* mainWindow, DataBase& db)
    : backupButtonMbr (0),
      comboAccountMbr (0),
      accountViewMbr(0),
      db(db),
      accountOverviewMbr(0),
      virtAccountOverviewMbr(0),
      unboundGroupMbr(0),
      mainWindow(mainWindow)
{

    addAndMakeVisible (backupButtonMbr = new TextButton (T("backupButton")));
    backupButtonMbr->setButtonText (T("Backup"));
    backupButtonMbr->addButtonListener (this);
    DBG(T("backup button created"));

    addAndMakeVisible (comboAccountMbr = new ComboBox (T("comboAccount")));
    updateComboAccount();
    comboAccountMbr->setEditableText (false);
    comboAccountMbr->setJustificationType (Justification::centredLeft);
    comboAccountMbr->addListener (this);
    DBG(T("combo created"));

    addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,0)));
    DBG(T("account view created"));

    addAndMakeVisible(accountOverviewMbr = new AccountOverview(&db, DataBase::RealAccount));
    DBG(T("real account overview created"));
    addAndMakeVisible(virtAccountOverviewMbr = new AccountOverview(&db, DataBase::VirtualAccount));
    DBG(T("vrtual account overview created"));

    addAndMakeVisible(unboundGroupMbr = new UnboundGroup(T("Unbound")));
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));
    DBG(T("unbound overview created"));

    setSize (700, 400);
}

MainComponent::~MainComponent()
{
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
    backupButtonMbr->setBounds (getWidth() - 2*(buttonWidth+boundary), getHeight() - boundary- buttonHeight, buttonWidth, buttonHeight);

    comboAccountMbr->setBounds (boundary*2 + overViewWidth, boundary, comboWidth , buttonHeight);

    accountViewMbr->setBounds(2*boundary+overViewWidth,
							  2*boundary+buttonHeight,
							  getWidth()-3*boundary-overViewWidth,
							  getHeight() -4*boundary-2*buttonHeight);

    int overViewHeightTot = (getHeight() - 4*boundary - unboundHeigth);
    int accountsTotal = db.size(DataBase::RealAccount)+db.size(DataBase::VirtualAccount)+6 ;// For balance and borders
    int heightReal = overViewHeightTot * (db.size(DataBase::RealAccount)+3)/accountsTotal;

    accountOverviewMbr->setBounds (boundary, boundary, overViewWidth, heightReal);
    virtAccountOverviewMbr->setBounds (boundary, boundary*2+heightReal, overViewWidth, overViewHeightTot-heightReal);
    unboundGroupMbr->setBounds(boundary, overViewHeightTot+3*boundary, overViewWidth, unboundHeigth);
}

void MainComponent::buttonClicked (Button* buttonThatWasClicked)
{

//        JUCEApplication::quit();
	if (buttonThatWasClicked == backupButtonMbr)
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
	// Order must follow MenuBarIds
    const tchar* const menuText[] = {
    		T("File"),
    		T("Edit"),
    		T("Help"),
    		0 };

    return StringArray ((const tchar**) menuText);

}

const PopupMenu MainComponent::getMenuForIndex(int menuIndex, const String& menuName)
{
    ApplicationCommandManager* const commandManager = mainWindow->commandManager;

    PopupMenu menu;

    switch (menuIndex)
    {
		case menuFile:
		{
			menu.addCommandItem (commandManager, showOpen);
			menu.addCommandItem (commandManager, showSave);

			menu.addSeparator();
			menu.addCommandItem (commandManager, StandardApplicationCommandIDs::quit);
			//menu.addCommandItem (commandManager, appQuit);
			break;
		}
		case menuEdit:
		{
			menu.addCommandItem (commandManager, showAddPost);
			menu.addSeparator();
			menu.addCommandItem (commandManager, showAddAccount);
			menu.addCommandItem (commandManager, showDeleteAccount);
			break;
		}
		case menuHelp:
		{
			menu.addCommandItem (commandManager, showHelp);
			menu.addCommandItem (commandManager, showAbout);

			break;
		}
		default:
			break;
    }
    return menu;
}

void MainComponent::menuItemSelected(int menuItemID, int topLevelMenuIndex)
{
	String text = T("menuItemSelected: ")+String(menuItemID);

	text += T("Toplevel : ")+ String(topLevelMenuIndex);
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
//    const CommandID ids[] = { 	showOpen,
//								showSave,
//								showAddPost,
//								showHelp,
//								showAbout    };

    for(int i= showStartNotUsed+1; i < showEndNotUsed; i++)
    {
    	commands.add(i);
    }
    //commands.add(StandardApplicationCommandIDs::quit);
    //commands.addArray (ids, numElementsInArray (ids));

}
void MainComponent::getCommandInfo(CommandID commandID, ApplicationCommandInfo & result)
{
    const String generalCategory (T("General"));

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

    case showAddAccount:
    	result.setInfo(T("Add Account"),T("Create a new account"), generalCategory, 0);
    	result.addDefaultKeypress (T('N'), ModifierKeys::commandModifier);
    	break;

    case showDeleteAccount:
    	result.setInfo(T("Delete Account"),T("Delete an account"), generalCategory, 0);
    	result.addDefaultKeypress (T('D'), ModifierKeys::commandModifier);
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
    switch (info.commandID)
    {
    case showOpen:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showSave:
    	db.save();
    	//AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showAddPost:
    	DialogWindow::showModalDialog(T("Add posts"), new NewPostDialog(&db), this, Colour (0xffc1d0ff),true);
    	//grabKeyboardFocus();
    	update();
    	break;
    case showAddAccount:
    	DialogWindow::showModalDialog(T("Add account"), new AddAccountDialog(&db), this, Colour(0xffc1d0ff),true );
    	update();
    	break;
    case showDeleteAccount:
    	DialogWindow::showModalDialog(T("Delete account"), new DeleteAccountDialog(&db), this, Colour(0xffc1d0ff), true);
    	update();
        break;

    case showHelp:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case showAbout:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    case StandardApplicationCommandIDs::quit:
    	DBG(T("Std quit called"));
//    	break;
//    case appQuit:
//    	DBG(T("AppQuit called"));
    	// Override standard quit behavior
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



void MainComponent::update()
{
	accountOverviewMbr->update();
	virtAccountOverviewMbr->update();
	updateComboAccount();
	comboBoxChanged(comboAccountMbr);
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));
}

void MainComponent::updateComboAccount()
{
	// If not first time - better remove all entries first
	comboAccountMbr->clear();

	// Add entries
    for(int i=0; i<db.size(DataBase::RealAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::RealAccount,i)->nameGet(),i+1);
    }
    for(int i=0; i<db.size(DataBase::VirtualAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::VirtualAccount,i)->nameGet(),i+1+db.size(DataBase::RealAccount));
    }
    comboAccountMbr->setSelectedId (db.size(DataBase::RealAccount)+1);
}
