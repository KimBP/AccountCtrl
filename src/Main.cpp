/*
  ==============================================================================

   Account Control - an attempt from KBP to replace
   a spreadsheet

   Copyright 2010 by Kim Bøndergaard.

  ==============================================================================
*/

#include "includes.h"
#include "MainComponent.h"
#include "DataBase.h"
#include "MainWindow.h"
#include "Options.h"

//==============================================================================
/** This is the application object that is started up when Juce starts. It handles
    the initialisation and shutdown of the whole application.
*/
class AccountCtrlApplication : public JUCEApplication
{
    /* Important! NEVER embed objects directly inside your JUCEApplication class! Use
       ONLY pointers to objects, which you should create during the initialise() method
       (NOT in the constructor!) and delete in the shutdown() method (NOT in the
       destructor!)

       This is because the application object gets created before Juce has been properly
       initialised, so any embedded objects would also get constructed too soon.
   */

	// Local components
	MainWindow* mainWindow;

public:
    //==============================================================================
    AccountCtrlApplication()
        : mainWindow (0)
    {
        // NEVER do anything in here that could involve any Juce function being called
        // - leave all your startup tasks until the initialise() method.
    }

    ~AccountCtrlApplication()
    {
        // Your shutdown() method should already have done all the things necessary to
        // clean up this app object, so you should never need to put anything in
        // the destructor.

        // Making any Juce calls in here could be very dangerous...
    }

    //==============================================================================
    void initialise (const String& commandLine)
    {
    	// Read resourse file
    	Options & options = SingletonOptions::Instance();

    	// Fetch data or initialize empty database
    	DataBase& db = SingletonDataBase::Instance(options.dataFileGet());
    	//db = new DataBase(options->dataFileGet());

        // just create the main window...
    	mainWindow = new MainWindow();

        /*  ..and now return, which will fall into to the main event
            dispatch loop, and this will run until something calls
            JUCEAppliction::quit().

            In this case, JUCEAppliction::quit() will be called by the
            hello world window being clicked.
        */
    }

    void shutdown()
    {
        // clear up..
    	SingletonOptions::Destroy();
    	SingletonDataBase::Destroy();
        if (mainWindow != 0)
            delete mainWindow;
    }

    void systemRequestedQuit()
    {
    	DataBase& db = SingletonDataBase::Instance();
    	if (db.isDataChanged())
    	{
    		if (AlertWindow::showOkCancelBox(AlertWindow::NoIcon,
											TRANS("Save changes?"),
											TRANS("Press OK to save changes you've made")
											,TRANS("OK")))
    		{
    			db.save(getApplicationVersion());
    		}
    	}
    	Options& options = SingletonOptions::Instance();
    	if (options.isDataChanged())
    	{
    		options.save(getApplicationMajor()*100 + getApplicationMinor());
    	}
   		JUCEApplication::getInstance()->quit();


    }
    //==============================================================================
    const String getApplicationName()
    {
        return T("Account Control");
    }

private:
    static int major;
    static int minor;


public:
    const int getApplicationMajor()
    {
    	return major;
    }

    const int getApplicationMinor()
    {
    	return minor;
    }

    const String getApplicationVersion()
    {
        return String(major*100) + "." + String(minor);
    }

    bool moreThanOneInstanceAllowed()
    {
        return true;
    }

    void anotherInstanceStarted (const String& commandLine)
    {
    }
};

int AccountCtrlApplication::major = 0;
int AccountCtrlApplication::minor = 43;

//==============================================================================
// This macro creates the application's main() function..
START_JUCE_APPLICATION (AccountCtrlApplication)
