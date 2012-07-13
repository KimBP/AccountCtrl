/*
 * AccountOverview.h
 *
 *  Created on: 24/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNTOVERVIEW_H_
#define ACCOUNTOVERVIEW_H_

#include "includes.h"
#include "DataBase.h"
#include "Options.h"

class AccountOverview; // Forward declaration

// =========================================================
// Listener class
class AccountOverviewListener
{
public:
	AccountOverviewListener(){};
	virtual ~AccountOverviewListener(){};

	virtual void rowSelected(AccountOverview* accOverview, int row) = 0;
};

// =========================================================
// Overview class
class AccountOverview :  public Component,
                         public TableListBoxModel
{
public:

private:
	DataBase& db;
	DataBase::AccountType accType;

	// Local object
	TableListBox *table;
	GroupComponent *groupComponent;
	Label *balanceLabel;

	// External object
	AccountOverviewListener *accOverviewListener;
	Options &options;

	enum {
		COL_ACC_NAME=1,
		COL_ACC_BAL
	};

public:
	AccountOverview(DataBase& db, DataBase::AccountType accType, Options& options);

	virtual ~AccountOverview();

	int getNumRows();
	void resized();

	void paintRowBackground (	Graphics& g,
								int rowNumber,
								int width,
								int height,
								bool rowIsSelected)
	{/* empty */};

	void paintCell(Graphics& g, int rowNumber, int columnId,
			int width,	int height,	bool isRowSelected);

	void paint ( Graphics& g);

	void update();

	// Publish TableListBox Function
    void deselectAllRows();
    void selectRow(int row);

    void addListener(AccountOverviewListener *listener);
	// ================================================
	// Overrides TableListBoxModel
	void cellClicked(int row, int colId, const MouseEvent& e);
};

#endif /* ACCOUNTOVERVIEW_H_ */
