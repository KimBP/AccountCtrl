/*
  ==============================================================================

 File not JUCER compliant

  ==============================================================================
*/

#ifndef __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
#define __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__

#include "includes.h"
#include "DataBase.h"
#include "Options.h"
#include "AccountView.h"
#include "AccountOverview.h"
#include "UnboundGroup.h"
#include "MainWindow.h"


//==============================================================================
class MainComponent  : public Component,
                       public ButtonListener,
                       public ComboBoxListener,
                       public MenuBarModel,
                       public ApplicationCommandTarget,
                       public AccountOverviewListener
{
public:
    //==============================================================================
    MainComponent (MainWindow* mainWindow, DataBase& db, Options& options);
    ~MainComponent();

    //==============================================================================


    //==============================================================================
    // Component overrides
    void paint (Graphics& g);
    void resized();

    //==============================================================================
    // ComboBoxListener overrides
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

    //==============================================================================
    // ButtonListener overrides
    void buttonClicked (Button* buttonThatWasClicked);

    ComponentBoundsConstrainer *const getConstrains();
    //==============================================================================
    juce_UseDebuggingNewOperator

private:
    enum CommandIDs
    {
    	showStartNotUsed = 0x2000,
    //	appQuit,
        showOpen,
   		showSave,
   		showAddPost,
   		showMoveMoney,
   		showApplyBudget,
   		showAddAccount,
   		showDeleteAccount,
   		showRenameAccount,
   		showBudget,
   		showHelp,
   		showAbout,
   		showEndNotUsed
    };

    enum MenuBarIds
    {
    	menuFile = 0,
    	menuEdit,
    	menuHelp,

    	menuTotalSize
    };



public:
    //==============================================================================
    // MenuBarModel overrides
    const StringArray getMenuBarNames();
    const PopupMenu   getMenuForIndex(int menuIndex, const String& menuName);
    void menuItemSelected(int menuItemID, int topLevelMenuIndex);

public:
    //==============================================================================
    // ApplicationCommandTarget overrides
    ApplicationCommandTarget* getNextCommandTarget();
    void getAllCommands(Array<CommandID>& commands);
    void getCommandInfo(CommandID commandID, ApplicationCommandInfo & result);
    bool perform(const InvocationInfo& info);


private:
	static const int boundary = 10;
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int overViewWidth = 250;
	static const int comboWidth = 200;
	static const int unboundHeigth = 50;

private:
    DataBase& db;
    Options& options;
    ComponentBoundsConstrainer constrains;
    //==============================================================================

    // Local components
    ComboBox* comboAccountMbr;
    AccountView* accountViewMbr;
    AccountOverview* accountOverviewMbr;
    AccountOverview* virtAccountOverviewMbr;
    UnboundGroup* unboundGroupMbr;

    // External components
    MainWindow* mainWindow;

private:
    void update();
    void updateComboAccount(int selectedId = 0); // id=0 means first virtual account
    //==============================================================================
    // (prevent copy constructor and operator= being generated..)
    MainComponent (const MainComponent&);
    const MainComponent& operator= (const MainComponent&);

	// ==============================================================
	// AccountOverviewListener
    void rowSelected(AccountOverview* accOverview, int row);


};


#endif   // __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
