/*
 * MainWindow.cpp
 *
 *  Created on: 28/10/2010
 *      Author: kbp
 */

#include "MainWindow.h"
#include "MainComponent.h"
#include <iostream>
#include "Options.h"

MainWindow::MainWindow()
: DocumentWindow ("Account Control",
                  Colours::lightgrey,
                  DocumentWindow::allButtons,
                  true)
{
	commandManager = new ApplicationCommandManager();

	// Create an instance of our main content component, and add it
	// to our window.
	MainComponent* const contentComponent = new MainComponent(this);

	commandManager->registerAllCommandsForTarget (contentComponent);
	commandManager->registerAllCommandsForTarget (JUCEApplication::getInstance());

    // this lets the command manager use keypresses that arrive in our window to send
    // out commands
    addKeyListener (commandManager->getKeyMappings());

    // Save these for later - the following will change options unattended
    Options& options = SingletonOptions::Instance();
    int width = options.widthGet();
    int height = options.heightGet();
	setContentOwned (contentComponent, true);

	// this tells the DocumentWindow to automatically create and manage a MenuBarComponent
    // which uses our contentComp as its MenuBarModel
	setMenuBar (contentComponent);

	// tells our menu bar model that it should watch this command manager for
    // changes, and send change messages accordingly.
	contentComponent->setApplicationCommandManagerToWatch (commandManager);

    setSize(width, height);
    options.markNotChanged();
	setVisible (true);
	setResizable(true, true);
	setConstrainer(contentComponent->getConstrains());
	setUsingNativeTitleBar(true);
	contentComponent->growToShowAllAccounts();
}


MainWindow::~MainWindow() {
	if (commandManager != 0)
	{
		delete commandManager;
	}
}

void MainWindow::resized()
{

	DocumentWindow::resized();
	Options& options = SingletonOptions::Instance();
	options.heightSet(getHeight());
	options.widthSet(getWidth());
}
//==============================================================================
void MainWindow::closeButtonPressed()
{
    // Route through systemRequestedQuit() so unsaved changes are handled
    // exactly as for the File->Quit menu item.
    JUCEApplication::getInstance()->systemRequestedQuit();
}
