/*
 * MainWindow.cpp
 *
 *  Created on: 28/10/2010
 *      Author: kbp
 */

#include "MainWindow.h"
#include "MainComponent.h"

MainWindow::MainWindow(DataBase& db)
: DocumentWindow (T("Account Control"),
                  Colours::lightgrey,
                  DocumentWindow::allButtons,
                  true)
{
	//commandManager = new ApplicationCommandManager();

	// Create an instance of our main content component, and add it
	// to our window.
	MainComponent* const contentComponent = new MainComponent(this, db);

	//commandManager->registerAllCommandsForTarget (contentComponent);
	//commandManager->registerAllCommandsForTarget (JUCEApplication::getInstance());

	setContentComponent (contentComponent, true, true);

	centreWithSize (getWidth(), getHeight());

	setVisible (true);
	setResizable(true, true);
	setConstrainer(contentComponent->getConstrains());
	setUsingNativeTitleBar(true);
}


MainWindow::~MainWindow() {}

//==============================================================================
void MainWindow::closeButtonPressed()
{
    // When the user presses the close button, we'll tell the app to quit. This
    // window will be deleted by our HelloWorldApplication::shutdown() method
    //
    JUCEApplication::quit();
}
