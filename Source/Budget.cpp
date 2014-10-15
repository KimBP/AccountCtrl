/*
 * Budget.cpp
 *
 *  Created on: 05/01/2011
 *      Author: kbp
 */

#include "Budget.h"
#include "Valeur.h"
#include "DataBase.h"


Budget::Budget()
{
	addAndMakeVisible(table = new TableListBox(T("budgetTable"), this));
	table->setColour(ListBox::backgroundColourId,Colour(0xffc1d0ff));
	table->getHeader().addColumn(TRANS("Account"), COL_ACC, 150, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Jan"), COL_JAN, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Feb"), COL_FEB, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Mar"), COL_MAR, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Apr"), COL_APR, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("May"), COL_MAY, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Jun"), COL_JUN, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Jul"), COL_JUL, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Aug"), COL_AUG, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Sep"), COL_SEP, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Oct"), COL_OCT, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Nov"), COL_NOV, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
	table->getHeader().addColumn(TRANS("Dec"), COL_DEC, 75, 30,-1,TableHeaderComponent::notResizableOrSortable);
}

Budget::~Budget() {
	deleteAndZero(table);
}

// ==============================================================================
// Overloads TableListBoxModel
int Budget::getNumRows()
{
	DataBase& db = SingletonDataBase::Instance();
	if (table)
	{
		return db.size(DataBase::RealAccount) + db.size(DataBase::VirtualAccount);//+1;
	}
	else
	{
		return 0;
	}
}
void Budget::paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
    if (rowIsSelected)
           g.fillAll (Colours::lightblue);
}

Account *Budget::getAccountFromRow(int rowNumber)
{
	DataBase& db = SingletonDataBase::Instance();
	if (rowNumber < db.size(DataBase::RealAccount))
	{
		return db.accountGet(DataBase::RealAccount, rowNumber);
	}
	else
	{
		int offset = db.size(DataBase::RealAccount);
		return db.accountGet(DataBase::VirtualAccount, rowNumber - offset);
	}
}

void Budget::paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
    String text=T("");
    Account *acc = getAccountFromRow(rowNumber);
	Justification just = Justification::centredLeft;

	g.setColour (Colours::black);

	if (columnId == COL_ACC)
	{
		text = acc->nameGet();
	}
	else
	{
		just = Justification::centredRight;
		if (acc->getBudget(columnId - COL_JAN)!= 0)
		{
			//double val = acc->getBudget(columnId - COL_JAN) / 100;
			//text = String(acc->getBudget(columnId - COL_JAN),2)+T("  ");
			//text = String (val,2) + T("  ");
			text = Valeur(acc->getBudget(columnId - COL_JAN)).asString();
		}
	}
	g.drawText(text,2,0,width-4, height, just, true);
	g.fillRect (width-1,0,1,height);
	g.setColour(Colours::black.withAlpha(0.2f));


}
Component *Budget::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
	if (columnId != COL_ACC)
	{
		Account *acc = getAccountFromRow(rowNumber);

		BudgetEditor *budgetEditor = static_cast<BudgetEditor*>(existingComponentToUpdate);
		if (budgetEditor == 0)
		{ // Component not yet created. Let's do that
			budgetEditor = new BudgetEditor(acc, rowNumber, columnId);
			//budgetEditor->setInputRestrictions(12,String("0123456789,.-"));
			budgetEditor->addListener(this);
			//budgetEditor->setSelectAllWhenFocused(true);
		}
		budgetEditor->update(acc, rowNumber, columnId);
		//double val = acc->getBudget(columnId-COL_JAN) / 100;
		//budgetEditor->setText(String(val,2));
		budgetEditor->setVal(acc->getBudget(columnId-COL_JAN));
//		budgetEditor->setText(Valeur(acc->getBudget(columnId-COL_JAN)).asString());
		if (0 == acc->getBudget(columnId-COL_JAN))
		{
			budgetEditor->clear();
		}
//		if (budgetEditor->getText() == String("0.00"))
//		{
//			budgetEditor->setText(String::empty);
//		}
		return budgetEditor;
	}
	return 0;
}

void Budget::sortOrderChanged(int newSortColumnId, bool isForwards)
{

}


void Budget::paint(Graphics &g)
{
}
void Budget::resized()
{
	if (table)
	{
		int width = getWidth();
		int height = getHeight();
		table->setBounds(0,0,width,height);
	}
}

// ==============================================================================
// Overloads TextEditor::Listener
void Budget::textEditorTextChanged (TextEditor &editor) {}
void Budget::textEditorReturnKeyPressed (TextEditor &editor) {}
void Budget::textEditorEscapeKeyPressed (TextEditor &editor) {}
void Budget::textEditorFocusLost (TextEditor &editor)
{
	BudgetEditor &budgetEditor = static_cast<BudgetEditor&>(editor);

	// Better convert ',' to '.'
//	String valText = budgetEditor.getText().replaceCharacter(juce_wchar(','),juce_wchar('.'));
	//double newVal = valText.getDoubleValue();
	//budgetEditor.setText(String(newVal,2));

	int newVal = budgetEditor.getVal();
	budgetEditor.setVal(newVal);
    if (0 == newVal)
    {
    	budgetEditor.clear();
    }
//	if (budgetEditor.getText() == String("0.00"))
//	{
//		budgetEditor.setText(String::empty);
//	}

	Account *acc = budgetEditor.getOwner();
	int colId = budgetEditor.getColNumber();
	if (newVal != acc->getBudget(colId - COL_JAN))
	{
		acc->setBudget(colId-COL_JAN, newVal);
		acc->pollute();
	}
}
