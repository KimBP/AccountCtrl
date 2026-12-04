/*
 * AccountOverview.cpp
 *
 *  Created on: 24/10/2010
 *      Author: kbp
 */

#include "../JuceLibraryCode/JuceHeader.h"
#include "AccountOverview.h"
#include "AccountView.h"
#include "Valeur.h"
#include "Options.h"

AccountOverview::AccountOverview(DataBase::AccountType accType)
: accType(accType)
, groupComponent(0)
, table(0)
, balanceLabel(0)
, accOverviewListener(0)
{
	DataBase& db = SingletonDataBase::Instance();
	addAndMakeVisible(groupComponent = new GroupComponent("GroupComponent"+String(accType),accType == DataBase::RealAccount ? "Accounts" : "Virtual Accounts"));
	addAndMakeVisible(table = new TableListBox("table", this));
	table->setColour(ListBox::backgroundColourId,Colour(0xffc1d0ff));
	table->getHeader().addColumn("Account", COL_ACC_NAME, 200, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn("Balance", COL_ACC_BAL, 150, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->setHeaderHeight(0);

	addAndMakeVisible(balanceLabel = new Label("balance", Valeur(db.accountGroupBalance(accType)).asString()));
}

AccountOverview::~AccountOverview() {
	deleteAndZero(groupComponent);
	deleteAndZero(table);
	deleteAndZero(balanceLabel);
}

static const int balanceHeight = 20;
static const int boundary = 20;

int AccountOverview::getIdealHeight()
{
	// Mirrors the layout in resized(): group frame, table, balance label
	return 2*boundary + balanceHeight
			+ table->getHeaderHeight()
			+ getNumRows() * table->getRowHeight()
			+ 2*table->getOutlineThickness();
}

void AccountOverview::resized()
{
	static const int balanceWidth = 110;
	int nameWidth = getWidth()-balanceWidth -2*boundary;
	int scrollbarWidth = 0;
	groupComponent->setBounds(0,0,getWidth(),getHeight());
	table->setBounds(boundary,boundary,getWidth()-2*boundary,getHeight()-2*boundary-balanceHeight);
	if(table->getVisibleContentWidth() < getWidth()-2*boundary)
	{
		scrollbarWidth = table->getVerticalScrollBar()->getWidth();
	}
	table->getHeader().setColumnWidth(1,nameWidth-scrollbarWidth);
	table->getHeader().setColumnWidth(2,balanceWidth);
	balanceLabel->setBounds(boundary, getHeight()-boundary-balanceHeight,getWidth()-2*boundary-scrollbarWidth, balanceHeight);
	balanceLabel->setFont(balanceHeight*0.7f);
	balanceLabel->setJustificationType(Justification::centredRight);

}
int AccountOverview::getNumRows()
{
	return SingletonDataBase::Instance().size(accType);
}

void AccountOverview::paintCell(Graphics& g, int rowNumber, int columnId,
								int width,	int height,	bool isRowSelected)
{
	g.setColour(Colours::black);
	g.setFont (height * 0.7f);

    if (isRowSelected)
    {
           g.fillAll (Colours::lightblue);
    }

	Account * acc = SingletonDataBase::Instance().accountGet(accType,rowNumber);
	if (COL_ACC_NAME == columnId)
	{
		String text = acc->nameGet();
		g.drawText(text,5,0,width,height, Justification::centredLeft,true);
	}
	if (COL_ACC_BAL == columnId)
	{
		if (acc->endValGet() < 0)
		{
			g.setColour(Colours::red);
		}
		String text = Valeur(acc->endValGet()).asString();
		g.drawText (text,5,0,width, height, Justification::centredRight, true);
	}
}

void AccountOverview::update()
{
	table->updateContent();
	balanceLabel->setText(Valeur(SingletonDataBase::Instance().accountGroupBalance(accType)).asString(), sendNotification);
	repaint();
}

void AccountOverview::paint ( Graphics& g)
{
    table->paint(g);
    groupComponent->paint(g);
}

void AccountOverview::deselectAllRows()
{
	table->deselectAllRows();

}

void AccountOverview::selectRow(int row)
{
	table->selectRow(row);
}

void AccountOverview::addListener(AccountOverviewListener *listener)
{
	accOverviewListener = listener;
}

void AccountOverview::cellClicked(int row, int colId, const MouseEvent& e)
{

	if (accOverviewListener)
	{
		accOverviewListener->rowSelected(this, row);
	}

	enum {
		LIST_ALL=1,
		REMOVE_CHECKED
	};
	if (e.mods.isRightButtonDown())
	{
		bool update=false;
		PopupMenu m;
		Account* acc = SingletonDataBase::Instance().accountGet(accType, row);

		m.addItem(LIST_ALL, TRANS("List all"));
		m.addItem(REMOVE_CHECKED, TRANS("Remove checked"));
		switch (m.showAt(Rectangle<int>  (e.getMouseDownScreenX(),e.getMouseDownScreenY(),0,0)))
		{
		case REMOVE_CHECKED:
		{
			String infoText = TRANS("This can't be undone");
				   infoText += "\n";
			       infoText += TRANS("Press 'OK' to continue");
				   infoText += "\n";
			       infoText += TRANS("Press 'Cancel' to regret");
				   infoText += "\n";
			bool res = AlertWindow::showOkCancelBox(AlertWindow::WarningIcon, TRANS("Removing checked posts"),infoText);
			if (res)
			{
				acc->removeChecked();
				update=true;
			}
			break;
		}
		case LIST_ALL:
		{
			Options& options = SingletonOptions::Instance();
			AccountView* accountView = new AccountView (acc,true,true,true);
			// Use the remembered size, but wide enough to show all columns,
			// and never wider than the screen
			const int maxWidth = Desktop::getInstance().getDisplays().getMainDisplay().userArea.getWidth() - 40;
			const int width = jmin(jmax(options.listWidthGet(), accountView->getIdealWidth()), maxWidth);
			accountView->setBounds(0,0,width, options.listHeightGet());
	    	DialogWindow::showModalDialog(acc->nameGet(), accountView, this, Colour (0xffc1d0ff),true,true,true);
	    	update=true;
	    	options.listHeightSet(accountView->getHeight());
	    	options.listWidthSet(accountView->getWidth());
	    	delete accountView;
			break;
		}
		default:
			break;
		}
		if (accOverviewListener && update)
		{
			accOverviewListener->rowSelected(this, row);
		}
	}
}


