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
#include "DataBase.h"
#include "Options.h"

//==============================================================================
MainComponent::MainComponent (MainWindow* mainWindow)
    : comboAccountMbr (0),
      accountViewMbr(0),
      accountOverviewMbr(0),
      virtAccountOverviewMbr(0),
      unboundGroupMbr(0),
      mainWindow(mainWindow)
{
	DataBase& db = SingletonDataBase::Instance();
    addAndMakeVisible (comboAccountMbr = new ComboBox ("comboAccount"));
    updateComboAccount();
    comboAccountMbr->setEditableText (false);
    comboAccountMbr->setJustificationType (Justification::centredLeft);
    comboAccountMbr->addListener (this);
    addAndMakeVisible(accountViewMbr = new AccountView (db.accountGet(DataBase::VirtualAccount,0)));
    addAndMakeVisible(accountOverviewMbr = new AccountOverview(DataBase::RealAccount));
    accountOverviewMbr->addListener(this);

    addAndMakeVisible(virtAccountOverviewMbr = new AccountOverview(DataBase::VirtualAccount));
    virtAccountOverviewMbr->addListener(this);

    addAndMakeVisible(unboundGroupMbr = new UnboundGroup("Unbound"));
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));

    setSize(40,40); // To be controlled by owner but reserce space for e.g. menubar
    db.addListener(this);
}

MainComponent::~MainComponent()
{
    SingletonDataBase::Instance().removeListener(this);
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
    const int idealReal = accountOverviewMbr->getIdealHeight();
    const int idealVirt = virtAccountOverviewMbr->getIdealHeight();
    const int idealTot = idealReal + idealVirt;
    int heightReal;
    if (overViewHeightTot >= idealTot)
    {   // Room for all: each list gets what it needs, extra space shared proportionally
        heightReal = idealReal + (overViewHeightTot - idealTot) * idealReal / idealTot;
    }
    else
    {   // Not enough room: scroll bars are unavoidable, split proportionally
        heightReal = overViewHeightTot * idealReal / idealTot;
    }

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

    	DataBase& db = SingletonDataBase::Instance();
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
StringArray MainComponent::getMenuBarNames()
{
    StringArray menuBar (TRANS("File"));
    menuBar.add(TRANS("Edit"));
    menuBar.add(TRANS("Help"));
    return menuBar;
}

PopupMenu MainComponent::getMenuForIndex(int menuIndex, const String& menuName)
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
    const String generalCategory ("General");

    switch (commandID)
    {
    case showOpen:
        result.setInfo (TRANS("Open file"), TRANS("Open file to read AccountCtrl data from"), generalCategory, 0);
        result.addDefaultKeypress ('O', ModifierKeys::commandModifier);
        break;

    case showSave:
        result.setInfo (TRANS("Save file"), TRANS("Save current AccountCtrl data"), generalCategory, 0);
        result.addDefaultKeypress ('S', ModifierKeys::commandModifier);
        break;

    case showAddPost:
        result.setInfo (TRANS("Add post"), TRANS("Add new posts"), generalCategory, 0);
        result.addDefaultKeypress ('P', ModifierKeys::commandModifier);
        break;

    case showMoveMoney:
    	result.setInfo (TRANS("Move Money"), TRANS("Move money between accounts"),generalCategory,0);
    	result.addDefaultKeypress ('M', ModifierKeys::commandModifier);
    	break;

    case showApplyBudget:
    	result.setInfo (TRANS("Apply Budget"), TRANS("Put monthly budget into accounts"),generalCategory,0);
    	result.addDefaultKeypress ('A', ModifierKeys::commandModifier);
    	break;

    case showAddAccount:
    	result.setInfo(TRANS("Add Account"),TRANS("Create a new account"), generalCategory, 0);
    	result.addDefaultKeypress ('N', ModifierKeys::commandModifier);
    	break;

    case showDeleteAccount:
    	result.setInfo(TRANS("Delete Account"),TRANS("Delete an account"), generalCategory, 0);
    	result.addDefaultKeypress ('D', ModifierKeys::commandModifier);
    	break;

    case showRenameAccount:
    	result.setInfo(TRANS("Rename Account"),TRANS("Rename account"), generalCategory, 0);
    	result.addDefaultKeypress ('R', ModifierKeys::commandModifier);
    	break;

    case showBudget:
    	result.setInfo(TRANS("Edit Budget"),TRANS("Edit Budget"), generalCategory, 0);
    	result.addDefaultKeypress ('B', ModifierKeys::commandModifier);
    	break;

    case showHelp:
        result.setInfo (TRANS("Help"), TRANS("Show Help"), generalCategory, 0);
        result.addDefaultKeypress ('H', ModifierKeys::commandModifier);
        break;

    case showAbout:
        result.setInfo (TRANS("About"), TRANS("Show Credits"), generalCategory, 0);
        result.addDefaultKeypress ('C', ModifierKeys::commandModifier);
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
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, "Not yet supported","To come later","OK");
        break;
    case showSave:
    {
        SingletonDataBase::Instance().save();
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
        Budget *budget = new Budget();   // sizes itself to fit the table
    	DialogWindow::showModalDialog(TRANS("Edit Budget"), budget, this, Colour(0xffc1d0ff), true, true, true);
    	delete budget;
    	update();
    	break;
    }
    case showHelp:
    	AlertWindow::showMessageBox (AlertWindow::NoIcon, "Not yet supported","To come later","OK");
        break;

    case showAbout:
    {
    	String about;
    	JUCEApplication *app = JUCEApplication::getInstance();
    	about = app->getApplicationName() + " version "+app->getApplicationVersion();
        about += "\n";
        about += TRANS("Data version") + " " + DataBase::fileVersion();
    	about += "\n\n";
    	about += TRANS("Powered by JUCE\n\n");
    	about += TRANS("Not for commercial use");
    	about += "\n\n";
        about += TRANS(CharPointer_UTF8("Copyright 2010..2026 - Kim B\xc3\xb8ndergaard"));
    	AlertWindow::showMessageBox (AlertWindow::InfoIcon, TRANS("About Account Control"),about,"OK");
        break;
    }
    case StandardApplicationCommandIDs::quit:
    	break;

    default:
        return false;
    };

    return true;
}


void MainComponent::growToShowAllAccounts()
{
    const int needed = accountOverviewMbr->getIdealHeight()
                     + virtAccountOverviewMbr->getIdealHeight()
                     + 4*boundary + unboundHeigth;
    const int missing = needed - getHeight();
    if (missing <= 0 || mainWindow == 0)
        return;

    // Keep the whole window, including its frame, on the screen
    const Rectangle<int> screen = Desktop::getInstance().getDisplays()
                                      .getDisplayContaining(mainWindow->getScreenBounds().getCentre()).userArea;
    int frame = 40; // Guess for title bar and border when the window manager hasn't told us
    if (ComponentPeer* peer = mainWindow->getPeer())
        if (peer->getFrameSize().getTopAndBottom() > 0)
            frame = peer->getFrameSize().getTopAndBottom();
    const int maxHeight = screen.getHeight() - frame;

    const int newHeight = jmin(mainWindow->getHeight() + missing, maxHeight);
    if (newHeight <= mainWindow->getHeight())
        return;

    // Move the window up if growing would push it below the screen
    const int y = jmax(screen.getY() + frame,
                       jmin(mainWindow->getY(), screen.getBottom() - newHeight));
    mainWindow->setBounds(mainWindow->getX(), y, mainWindow->getWidth(), newHeight);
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
	growToShowAllAccounts();
	resized();
	updateComboAccount();
	comboBoxChanged(comboAccountMbr);
	DataBase& db = SingletonDataBase::Instance();
    unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));
}

void MainComponent::updateComboAccount(int selectedId)
{
	// If not first time - better remove all entries first
	comboAccountMbr->clear();
	DataBase& db = SingletonDataBase::Instance();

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
	row++; // To comply with combo id counting

	if(accOverview == accountOverviewMbr)
	{
		virtAccountOverviewMbr->deselectAllRows();
		updateComboAccount(row);
		// Update combo
	}
	if(accOverview == virtAccountOverviewMbr)
	{
		accountOverviewMbr->deselectAllRows();
		updateComboAccount(row + SingletonDataBase::Instance().size(DataBase::RealAccount));
		// Update combo
	}
}

void MainComponent::postsChanged()
{
	// The account view reloads itself; balances need updating here.
	// Not update(): it would delete the account view, which may be the
	// one whose menu edited the posts.
	accountOverviewMbr->update();
	virtAccountOverviewMbr->update();
	DataBase& db = SingletonDataBase::Instance();
	unboundGroupMbr->setVal(db.accountGroupBalance(DataBase::RealAccount)-db.accountGroupBalance(DataBase::VirtualAccount));
}
