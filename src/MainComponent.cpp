/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"
#include "NewPostDialog.h"
#include "AddAccountDialog.h"
#include "DeleteAccountDialog.h"
#include "MoveMoneyDialog.h"


//==============================================================================
MainComponent::MainComponent (MainWindow* mainWindow, DataBase& db)
    : comboAccountMbr (0),
      accountViewMbr(0),
      db(db),
      accountOverviewMbr(0),
      virtAccountOverviewMbr(0),
      unboundGroupMbr(0),
      mainWindow(mainWindow)
{
    addAndMakeVisible (comboAccountMbr = new ComboBox (T("comboAccount")));
    updateComboAccount();
    comboAccountMbr->setEditableText (false);
    comboAccountMbr->setJustificationType (Justification::centredLeft);
    comboAccountMbr->addListener (this);

    addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,0)));

    addAndMakeVisible(accountOverviewMbr = new AccountOverview(&db, DataBase::RealAccount));
    accountOverviewMbr->addListener(this);

    addAndMakeVisible(virtAccountOverviewMbr = new AccountOverview(&db, DataBase::VirtualAccount));
    virtAccountOverviewMbr->addListener(this);

    addAndMakeVisible(unboundGroupMbr = new UnboundGroup(T("Unbound")));
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));

    setSize (700, 400);
}

MainComponent::~MainComponent()
{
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
    comboAccountMbr->setBounds (boundary*2 + overViewWidth, boundary, comboWidth , buttonHeight);

    accountViewMbr->setBounds(2*boundary+overViewWidth,
							  2*boundary+buttonHeight,
							  getWidth()-3*boundary-overViewWidth,
							  getHeight() -3*boundary-buttonHeight);

    int overViewHeightTot = (getHeight() - 4*boundary - unboundHeigth);
    int accountsTotal = db.size(DataBase::RealAccount)+db.size(DataBase::VirtualAccount)+6 ;// For balance and borders
    int heightReal = overViewHeightTot * (db.size(DataBase::RealAccount)+3)/accountsTotal;

    accountOverviewMbr->setBounds (boundary, boundary, overViewWidth, heightReal);
    virtAccountOverviewMbr->setBounds (boundary, boundary*2+heightReal, overViewWidth, overViewHeightTot-heightReal);
    unboundGroupMbr->setBounds(boundary, overViewHeightTot+3*boundary, overViewWidth, unboundHeigth);
}

void MainComponent::buttonClicked (Button* buttonThatWasClicked)
{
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

          accountOverviewMbr->deselectAllRows();
          virtAccountOverviewMbr->selectRow(id);
    	}
    	else
    	{ // Real account
     		id -= 1; // To get index starting from 0
            addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::RealAccount,id)));

    		virtAccountOverviewMbr->deselectAllRows();
            accountOverviewMbr->selectRow(id);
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
			menu.addCommandItem (commandManager, showMoveMoney);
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
}


//==============================================================================
ApplicationCommandTarget* MainComponent::getNextCommandTarget()
{
    return findFirstTargetParentComponent();
}

void MainComponent::getAllCommands(Array<CommandID>& commands)
{
    for(int i= showStartNotUsed+1; i < showEndNotUsed; i++)
    {
    	commands.add(i);
    }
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

    case showMoveMoney:
    	result.setInfo (T("Move Money"), T("Move money between accounts"),generalCategory,0);
    	result.addDefaultKeypress (T('M'), ModifierKeys::commandModifier);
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
    case showMoveMoney:
    	DialogWindow::showModalDialog(T("Move money"), new MoveMoneyDialog(&db), this, Colour(0xffc1d0ff),true);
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
    {
    	String about;
    	JUCEApplication *app = JUCEApplication::getInstance();
    	about = app->getApplicationName() + T(" version ")+app->getApplicationVersion();
    	about += "\n\n";
    	about += T("Powered by JUCE\n\n");
    	about += T("Ikke for kommerciel brug\n\n");
    	about += T("Copright 2010 - Kim Bøndergaard");
    	AlertWindow::showMessageBox (AlertWindow::InfoIcon, T("About Account Control"),about,T("OK"));
        break;
    }
    case StandardApplicationCommandIDs::quit:
    	DBG(T("Std quit called"));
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

void MainComponent::updateComboAccount(int selectedId)
{
	// If not first time - better remove all entries first
	comboAccountMbr->clear();

	// Add entries
    for(int i=0; i<db.size(DataBase::RealAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::RealAccount,i)->nameGet(),i+1);
    }
    comboAccountMbr->addSeparator();
    for(int i=0; i<db.size(DataBase::VirtualAccount);i++)
    {
    	comboAccountMbr->addItem (db.accountGet(DataBase::VirtualAccount,i)->nameGet(),i+1+db.size(DataBase::RealAccount));
    }
    if (selectedId == 0)
    {
    	selectedId = db.size(DataBase::RealAccount)+1;
    }
    comboAccountMbr->setSelectedId (selectedId);
}


void MainComponent::rowSelected(AccountOverview* accOverview, int row)
{
	//DBG(T("rowSelected called"));
	row++; // To comply with combo id counting

	if(accOverview == accountOverviewMbr)
	{
		//DBG(T("Selected row in real accs: ")+String(row))
		virtAccountOverviewMbr->deselectAllRows();
		updateComboAccount(row);
		// Update combo
	}
	if(accOverview == virtAccountOverviewMbr)
	{
		//DBG(T("Selected row in virt accs: ")+String(row))
		accountOverviewMbr->deselectAllRows();
		updateComboAccount(row+db.size(DataBase::RealAccount));
		// Update combo
	}
}
