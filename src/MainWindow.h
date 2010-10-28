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

class MainWindow : 	public DocumentWindow/*,
					public MenuBarModel,
					public ApplicationCommandTarget*/

{
public:
	ApplicationCommandManager* commandManager;

public:
	MainWindow(DataBase &db);
	virtual ~MainWindow();

	void closeButtonPressed();

};

#endif /* MAINWINDOW_H_ */
