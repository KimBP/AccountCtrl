/*
  ==============================================================================

  This is an automatically generated file created by the Jucer!

  Creation date:  23 Oct 2010 1:37:40 pm

  Be careful when adding custom code to these files, as only the code within
  the "//[xyz]" and "//[/xyz]" sections will be retained when the file is loaded
  and re-saved.

  Jucer version: 1.12

  ------------------------------------------------------------------------------

  The Jucer is part of the JUCE library - "Jules' Utility Class Extensions"
  Copyright 2004-6 by Raw Material Software ltd.

  ==============================================================================
*/

#ifndef __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
#define __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__

//[Headers]     -- You can add your own extra header files here --
#include "includes.h"
#include "DataBase.h"
#include "AccountView.h"
#include "AccountOverview.h"

//[/Headers]



//==============================================================================
/**
                                                                    //[Comments]
    An auto-generated component, created by the Jucer.

    Describe your class and how it works here!
                                                                    //[/Comments]
*/
class MainComponent  : public Component,
                       public ButtonListener,
                       public ComboBoxListener
{
public:
    //==============================================================================
    MainComponent (DataBase& db);
    ~MainComponent();

    //==============================================================================
    //[UserMethods]     -- You can add your own custom methods in this section.
    //[/UserMethods]

    void paint (Graphics& g);
    void resized();
    void buttonClicked (Button* buttonThatWasClicked);
    void comboBoxChanged (ComboBox* comboBoxThatHasChanged);


    //==============================================================================
    juce_UseDebuggingNewOperator

private:
    //[UserVariables]   -- You can add your own custom variables in this section.
    DataBase& db;
    //[/UserVariables]

    //==============================================================================
    TextButton* quitButton;
    TextButton* addButtonMbr;
    TextButton* backupButtonMbr;
    ComboBox* comboAccountMbr;
    //GroupComponent* groupAccountsMbr;
    GroupComponent* groupVirtAccountsMbr;
    AccountView* accountViewMbr;
    AccountOverview* accountOverviewMbr;

    //==============================================================================
    // (prevent copy constructor and operator= being generated..)
    MainComponent (const MainComponent&);
    const MainComponent& operator= (const MainComponent&);
};


#endif   // __JUCER_HEADER_MAINCOMPONENT_MAINCOMPONENT_6AA12A02__
