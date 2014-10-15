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
	MainWindow();
	virtual ~MainWindow();

	void resized();

	void closeButtonPressed();

private:
};

#endif /* MAINWINDOW_H_ */
