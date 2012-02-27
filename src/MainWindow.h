/*
 * MainWindow.h
 *
 *  Created on: 28/10/2010
 *      Author: kbp
 */

#ifndef MAINWINDOW_H_
#define MAINWINDOW_H_

#include "includes.h"
#include "DataBase.h"
#include "Options.h"

class MainWindow : 	public DocumentWindow

{
public:
	// Local component
	ApplicationCommandManager* commandManager;

public:
	MainWindow(DataBase &db,Options &options);
	virtual ~MainWindow();

	void resized();

	void closeButtonPressed();

private:
	Options& options_;
};

#endif /* MAINWINDOW_H_ */
