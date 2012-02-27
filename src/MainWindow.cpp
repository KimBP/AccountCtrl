/*
 * MainWindow.cpp
 *
 *  Created on: 28/10/2010
 *      Author: kbp
 */

#include "MainWindow.h"
#include "MainComponent.h"

MainWindow::MainWindow(DataBase& db, Options& options)
: DocumentWindow (T("Account Control"),
                  Colours::lightgrey,
                  DocumentWindow::allButtons,
                  true)
  , options_(options)
{
	commandManager = new ApplicationCommandManager();

	// Create an instance of our main content component, and add it
	// to our window.
	MainComponent* const contentComponent = new MainComponent(this, db, options_);

	commandManager->registerAllCommandsForTarget (contentComponent);
	commandManager->registerAllCommandsForTarget (JUCEApplication::getInstance());

    // this lets the command manager use keypresses that arrive in our window to send
    // out commands
    addKeyListener (commandManager->getKeyMappings());

	setContentComponent (contentComponent, true, true);

    // this tells the DocumentWindow to automatically create and manage a MenuBarComponent
    // which uses our contentComp as its MenuBarModel
    setMenuBar (contentComponent);

    // tells our menu bar model that it should watch this command manager for
    // changes, and send change messages accordingly.
    contentComponent->setApplicationCommandManagerToWatch (commandManager);

	//centreWithSize (options.widthGet(), options.heightGet());
    centreWithSize(getWidth(), getHeight());

	setVisible (true);
	setResizable(true, true);
	setConstrainer(contentComponent->getConstrains());
	setUsingNativeTitleBar(true);
}


MainWindow::~MainWindow() {
	if (commandManager != 0)
	{
		delete commandManager;
	}
}

void MainWindow::resized()
{
	DBG(T("Main window resized:"));
	DocumentWindow::resized();
	options_.heightSet(getHeight());
	options_.widthSet(getWidth());
}
//==============================================================================
void MainWindow::closeButtonPressed()
{
    // When the user presses the close button, we'll tell the app to quit. This
    // window will be deleted by our HelloWorldApplication::shutdown() method
    //
    JUCEApplication::quit();
}
