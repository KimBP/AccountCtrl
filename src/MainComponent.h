/*
  ==============================================================================

 File not JUCER compliant

  ==============================================================================
*/

#ifndef __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
#define __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__

#include "includes.h"
#include "DataBase.h"
#include "AccountView.h"
#include "AccountOverview.h"
#include "UnboundGroup.h"



//==============================================================================
class MainComponent  : public Component,
                       public ButtonListener,
                       public ComboBoxListener
{
public:
    //==============================================================================
    MainComponent (DataBase& db);
    ~MainComponent();

    //==============================================================================

    void paint (Graphics& g);
    void resized();
    void buttonClicked (Button* buttonThatWasClicked);
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged);

    ComponentBoundsConstrainer *const getConstrains();
    //==============================================================================
    juce_UseDebuggingNewOperator

private:
	static const int boundary = 10;
	static const int buttonWidth = 80;
	static const int buttonHeight = 30;
	static const int overViewWidth = 250;
	static const int comboWidth = 200;
	static const int unboundHeigth = 50;

private:
    DataBase& db;
    ComponentBoundsConstrainer constrains;
    //==============================================================================
    TextButton* quitButton;
    TextButton* addButtonMbr;
    TextButton* backupButtonMbr;
    ComboBox* comboAccountMbr;
    AccountView* accountViewMbr;
    AccountOverview* accountOverviewMbr;
    AccountOverview* virtAccountOverviewMbr;
    UnboundGroup* unboundGroupMbr;

    //==============================================================================
    // (prevent copy constructor and operator= being generated..)
    MainComponent (const MainComponent&);
    const MainComponent& operator= (const MainComponent&);
};


#endif   // __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
