/*
  ==============================================================================

  This is NOT Jucer compatible anymore

  ==============================================================================
*/


#include "MainComponent.h"
#include "NewPostDialog.h"
#include "AddAccountDialog.h"
#include "DeleteAccountDialog.h"
#include "RenameAccountDialog.h"
#include "MoveMoneyDialog.h"
#include "Budget.h"
#include "ApplyBudgetDialog.h"

//==============================================================================
MainComponent::MainComponent (MainWindow* mainWindow, Options& options)
    : comboAccountMbr (0),
      accountViewMbr(0),
      options(options),
      accountOverviewMbr(0),
      virtAccountOverviewMbr(0),
      unboundGroupMbr(0),
      mainWindow(mainWindow)
{
	DataBase& db = DataBase::Instance();
    addAndMakeVisible (comboAccountMbr = new ComboBox (T("comboAccount")));
    updateComboAccount();
    comboAccountMbr->setEditableText (false);
    comboAccountMbr->setJustificationType (Justification::centredLeft);
    comboAccountMbr->addListener (this);

    addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,0)));

    addAndMakeVisible(accountOverviewMbr = new AccountOverview(DataBase::RealAccount, options));
    accountOverviewMbr->addListener(this);

    addAndMakeVisible(virtAccountOverviewMbr = new AccountOverview(DataBase::VirtualAccount, options));
    virtAccountOverviewMbr->addListener(this);

    addAndMakeVisible(unboundGroupMbr = new UnboundGroup(T("Unbound")));
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));

    setSize(40,40); // To be controlled by owner but reserce space for e.g. menubar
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
    DataBase& db = DataBase::Instance();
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

    	DataBase& db = DataBase::Instance();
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
    StringArray menuBar (TRANS("File"));
    menuBar.add(TRANS("Edit"));
    menuBar.add(TRANS("Help"));
    return menuBar;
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
			menu.addCommandItem (commandManager, showApplyBudget);
			menu.addSeparator();
			menu.addCommandItem (commandManager, showAddAccount);
			menu.addCommandItem (commandManager, showDeleteAccount);
			menu.addCommandItem (commandManager, showRenameAccount);
			menu.addSeparator();
			menu.addCommandItem (commandManager, showBudget);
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
//	String text = T("menuItemSelected: ")+String(menuItemID);
//	text += T("Toplevel : ")+ String(topLevelMenuIndex);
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
        result.setInfo (TRANS("Open file"), TRANS("Open file to read AccountCtrl data from"), generalCategory, 0);
        result.addDefaultKeypress (T('O'), ModifierKeys::commandModifier);
        break;

    case showSave:
        result.setInfo (TRANS("Save file"), TRANS("Save current AccountCtrl data"), generalCategory, 0);
        result.addDefaultKeypress (T('S'), ModifierKeys::commandModifier);
        break;

    case showAddPost:
        result.setInfo (TRANS("Add post"), TRANS("Add new posts"), generalCategory, 0);
        result.addDefaultKeypress (T('P'), ModifierKeys::commandModifier);
        break;

    case showMoveMoney:
    	result.setInfo (TRANS("Move Money"), TRANS("Move money between accounts"),generalCategory,0);
    	result.addDefaultKeypress (T('M'), ModifierKeys::commandModifier);
    	break;

    case showApplyBudget:
    	result.setInfo (TRANS("Apply Budget"), TRANS("Put monthly budget into accounts"),generalCategory,0);
    	result.addDefaultKeypress (T('A'), ModifierKeys::commandModifier);
    	break;

    case showAddAccount:
    	result.setInfo(TRANS("Add Account"),TRANS("Create a new account"), generalCategory, 0);
    	result.addDefaultKeypress (T('N'), ModifierKeys::commandModifier);
    	break;

    case showDeleteAccount:
    	result.setInfo(TRANS("Delete Account"),TRANS("Delete an account"), generalCategory, 0);
    	result.addDefaultKeypress (T('D'), ModifierKeys::commandModifier);
    	break;

    case showRenameAccount:
    	result.setInfo(TRANS("Rename Account"),TRANS("Rename account"), generalCategory, 0);
    	result.addDefaultKeypress (T('R'), ModifierKeys::commandModifier);
    	break;

    case showBudget:
    	result.setInfo(TRANS("Edit Budget"),TRANS("Edit Budget"), generalCategory, 0);
    	result.addDefaultKeypress (T('B'), ModifierKeys::commandModifier);
    	break;

    case showHelp:
        result.setInfo (TRANS("Help"), TRANS("Show Help"), generalCategory, 0);
        result.addDefaultKeypress (T('H'), ModifierKeys::commandModifier);
        break;

    case showAbout:
        result.setInfo (TRANS("About"), TRANS("Show Credits"), generalCategory, 0);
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
    {
    	JUCEApplication *app = JUCEApplication::getInstance();
    	DataBase::Instance().save(app->getApplicationVersion());
    	//AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;
    }
    case showAddPost:
    {
    	NewPostDialog *dlg = new NewPostDialog();
    	DialogWindow::showModalDialog(TRANS("Add posts"), dlg, this, Colour (0xffc1d0ff),true);
    	delete dlg;
    	//grabKeyboardFocus();
    	update();
    	break;
    }
    case showMoveMoney:
    {
    	MoveMoneyDialog *dlg = new MoveMoneyDialog();
    	DialogWindow::showModalDialog(TRANS("Move money"), dlg, this, Colour(0xffc1d0ff),true);
    	delete dlg;
    	update();
    	break;
    }
    case showApplyBudget:
    {
    	ApplyBudgetDialog *dlg = new ApplyBudgetDialog();
    	DialogWindow::showModalDialog(TRANS("Apply Budget"), dlg, this, Colour(0xffc1d0ff), true);
    	delete dlg;
    	update();
    	break;
    }

    case showAddAccount:
    {
    	AddAccountDialog *dlg = new AddAccountDialog();
    	DialogWindow::showModalDialog(TRANS("Add account"), dlg, this, Colour(0xffc1d0ff),true );
    	delete dlg;
    	update();
    	break;
    }
    case showDeleteAccount:
    {
    	DeleteAccountDialog *dlg = new DeleteAccountDialog();
    	DialogWindow::showModalDialog(TRANS("Delete account"), dlg, this, Colour(0xffc1d0ff), true);
    	delete dlg;
    	update();
        break;
    }

    case showRenameAccount:
    {
    	RenameAccountDialog *dlg = new RenameAccountDialog();
    	DialogWindow::showModalDialog(TRANS("Rename account"), dlg, this, Colour(0xffc1d0ff), true);
    	delete dlg;
    	update();
        break;
    }

    case showBudget:
    {
    	Budget *budget = new Budget();
    	budget->setBounds(0,0,800, 600);
    	DialogWindow::showModalDialog(TRANS("Edit Budget"), budget, this, Colour(0xffc1d0ff), true, true, true);
    	delete budget;
    	update();
    	break;
    }
    case showHelp:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, T("Not yet supported"),T("To come later"),T("OK"));
        break;

    case showAbout:
    {
    	String about;
    	JUCEApplication *app = JUCEApplication::getInstance();
    	about = app->getApplicationName() + T(" version ")+app->getApplicationVersion();
    	about += "\n\n";
    	about += TRANS("Powered by JUCE\n\n");
    	about += TRANS("Not for commercial use");
    	about += T("\n\n");
    	about += TRANS("Copyright 2010 - Kim Boendergaard");
    	AlertWindow::showMessageBox (AlertWindow::InfoIcon, TRANS("About Account Control"),about,T("OK"));
        break;
    }
    case StandardApplicationCommandIDs::quit:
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
	DataBase& db = DataBase::Instance();
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));
}

void MainComponent::updateComboAccount(int selectedId)
{
	// If not first time - better remove all entries first
	comboAccountMbr->clear();

	DataBase& db = DataBase::Instance();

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
		updateComboAccount(row+DataBase::Instance().size(DataBase::RealAccount));
		// Update combo
	}
}
