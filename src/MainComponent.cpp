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

//[Headers] You can add your own extra header files here...
//[/Headers]

#include "MainComponent.h"


//[MiscUserDefs] You can add your own user definitions and misc code here...
//[/MiscUserDefs]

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

    //comboAccountMbr->addItem (T("Acc-1"), 1);
    comboAccountMbr->addListener (this);

    addAndMakeVisible (groupAccountsMbr = new GroupComponent (T("groupAccounts"),
                                                              T("Accounts")));

    addAndMakeVisible (groupVirtAccountsMbr = new GroupComponent (T("groupVirtAccounts"),
                                                                  T("Virtual Accounts")));

    addAndMakeVisible (accountViewMbr = new AccountView (db.virtAccountGet(0)));

    DBG(accountViewMbr->isVisible()?"accountView is visible":"accountView not visible");
    //[UserPreSize]
    //[/UserPreSize]

    setSize (1000, 800);

    //[Constructor] You can add your own custom stuff here..
    //[/Constructor]
}

MainComponent::~MainComponent()
{
    //[Destructor_pre]. You can add your own custom destruction code here..
    //[/Destructor_pre]

    deleteAndZero (quitButton);
    deleteAndZero (groupAccountsMbr);
    deleteAndZero (addButtonMbr);
    deleteAndZero (backupButtonMbr);
    deleteAndZero (comboAccountMbr);
    deleteAndZero (groupVirtAccountsMbr);
    deleteAndZero (accountViewMbr);

    //[Destructor]. You can add your own custom destruction code here..
    //[/Destructor]
}

//==============================================================================
void MainComponent::paint (Graphics& g)
{
    //[UserPrePaint] Add your own custom painting code here..
    //[/UserPrePaint]

    g.fillAll (Colour (0xffc1d0ff));

    //[UserPaint] Add your own custom painting code here..
    //[/UserPaint]
}

void MainComponent::resized()
{

    addButtonMbr->setBounds (getWidth() - 265, getHeight() - 36, 86, 32);
    backupButtonMbr->setBounds (getWidth() - 177, getHeight() - 36, 86, 32);
    groupAccountsMbr->setBounds (16, 16, 256, 175);
    comboAccountMbr->setBounds (280, 24, 150, 24);
    groupVirtAccountsMbr->setBounds (16, 200, 248, 150);
    accountViewMbr->setBounds(400, 200, 200,200);
    quitButton->setBounds (getWidth() - 88, getHeight() - 36, 86, 32);
    //[UserResized] Add your own custom resize handling here..
    //[/UserResized]
}

void MainComponent::buttonClicked (Button* buttonThatWasClicked)
{
    //[UserbuttonClicked_Pre]
    //[/UserbuttonClicked_Pre]

    if (buttonThatWasClicked == quitButton)
    {
        //[UserButtonCode_quitButton] -- add your button handler code here..

        JUCEApplication::quit();

        //[/UserButtonCode_quitButton]
    }
    else if (buttonThatWasClicked == addButtonMbr)
    {
        //[UserButtonCode_addButtonMbr] -- add your button handler code here..
        //[/UserButtonCode_addButtonMbr]
    }
    else if (buttonThatWasClicked == backupButtonMbr)
    {
        //[UserButtonCode_backupButtonMbr] -- add your button handler code here..
        //[/UserButtonCode_backupButtonMbr]
    }

    //[UserbuttonClicked_Post]
    //[/UserbuttonClicked_Post]
}

void MainComponent::comboBoxChanged (ComboBox* comboBoxThatHasChanged)
{
    //[UsercomboBoxChanged_Pre]
    //[/UsercomboBoxChanged_Pre]

    if (comboBoxThatHasChanged == comboAccountMbr)
    {
        //[UserComboBoxCode_comboAccountMbr] -- add your combo box handling code here..
        //[/UserComboBoxCode_comboAccountMbr]
    }

    //[UsercomboBoxChanged_Post]
    //[/UsercomboBoxChanged_Post]
}



//[MiscUserCode] You can add your own definitions of your custom methods or any other code here...
//[/MiscUserCode]


//==============================================================================
#if 0
/*  -- Jucer information section --

    This is where the Jucer puts all of its metadata, so don't change anything in here!

BEGIN_JUCER_METADATA

<JUCER_COMPONENT documentType="Component" className="MainComponent" componentName=""
                 parentClasses="public Component" constructorParams="" variableInitialisers=""
                 snapPixels="8" snapActive="1" snapShown="1" overlayOpacity="0.330000013"
                 fixedSize="0" initialWidth="600" initialHeight="400">
  <BACKGROUND backgroundColour="ffc1d0ff"/>
  <TEXTBUTTON name="" id="bcf4f7b0888effe5" memberName="quitButton" virtualName=""
              explicitFocusOrder="0" pos="88R 36R 88 32" buttonText="Quit"
              connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <GROUPCOMPONENT name="groupAccounts" id="5b9750a8686f3a85" memberName="groupAccountsMbr"
                  virtualName="" explicitFocusOrder="0" pos="16 16 256 175" title="Accounts"/>
  <TEXTBUTTON name="addButton" id="fda4fd5b7e98901c" memberName="addButtonMbr"
              virtualName="" explicitFocusOrder="0" pos="265R 37R 86 32" buttonText="Add"
              connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <TEXTBUTTON name="backupButton" id="e128beb91ddd7b16" memberName="backupButtonMbr"
              virtualName="" explicitFocusOrder="0" pos="177R 496 86 32" buttonText="Backup"
              connectedEdges="0" needsCallback="1" radioGroupId="0"/>
  <COMBOBOX name="comboAccount" id="36ced17b2111ce3c" memberName="comboAccountMbr"
            virtualName="" explicitFocusOrder="0" pos="280 24 150 24" editable="0"
            layout="33" items="Acc-1&#10;Acc-2&#10;Acc-3&#10;VirtAcc-1&#10;VirtAcc-2" textWhenNonSelected=""
            textWhenNoItems="(no choices)"/>
  <GROUPCOMPONENT name="groupVirtAccounts" id="8fb1f739335f653" memberName="groupVirtAccountsMbr"
                  virtualName="" explicitFocusOrder="0" pos="16 200 248 150" title="Virtual Accounts"/>
</JUCER_COMPONENT>

END_JUCER_METADATA
*/
#endif
