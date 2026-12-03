/*
 * Budget.cpp
 *
 *  Created on: 05/01/2011
 *      Author: kbp
 */

#include "Budget.h"
#include "Valeur.h"
#include "DataBase.h"

static const Colour sumRowColour (0xffa9bbef);   // a shade darker than the table background

Budget::Budget()
{
	addAndMakeVisible(table = new TableListBox("budgetTable", this));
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
	table->getHeader().addColumn(TRANS("Year"), COL_YEAR, 90, 30,-1,TableHeaderComponent::notResizableOrSortable);

	// Size to show the whole table, but never more than fits on the screen.
	// Leave room for the dialog's title bar and borders.
	const Rectangle<int> screen = Desktop::getInstance().getDisplays().getMainDisplay().userArea;
	const int maxWidth  = screen.getWidth() - 40;
	const int maxHeight = screen.getHeight() - 80;
	const int scrollBar = table->getViewport()->getScrollBarThickness();

	int height = table->getHeaderHeight() + getNumRows() * table->getRowHeight() + 2;
	int width  = table->getHeader().getTotalWidth() + 2;
	if (height > maxHeight)
	{
		height = maxHeight;
		width += scrollBar;   // a vertical scroll bar will appear
	}
	if (width > maxWidth)
	{
		width = maxWidth;
		height = jmin(height + scrollBar, maxHeight);  // and a horizontal one
	}
	setSize(width, height);
}

Budget::~Budget() {
	deleteAndZero(table);
}

// ==============================================================================
// Row layout:
//   real accounts, "Sum real", virtual accounts, "Sum virtual", "Real - Virtual"

Budget::RowKind Budget::getRowKind(int rowNumber) const
{
	DataBase& db = SingletonDataBase::Instance();
	const int numReal = db.size(DataBase::RealAccount);
	const int numVirt = db.size(DataBase::VirtualAccount);

	if (rowNumber < numReal)                return ROW_REAL;
	if (rowNumber == numReal)               return ROW_REAL_SUM;
	if (rowNumber <= numReal + numVirt)     return ROW_VIRT;
	if (rowNumber == numReal + numVirt + 1) return ROW_VIRT_SUM;
	return ROW_DIFF;
}

Account *Budget::getAccountFromRow(int rowNumber) const
{
	DataBase& db = SingletonDataBase::Instance();
	switch (getRowKind(rowNumber))
	{
	case ROW_REAL:
		return db.accountGet(DataBase::RealAccount, rowNumber);
	case ROW_VIRT:
		return db.accountGet(DataBase::VirtualAccount, rowNumber - db.size(DataBase::RealAccount) - 1);
	default:
		return 0;   // a sum line
	}
}

int Budget::groupSum(DataBase::AccountType accType, int monthIdx) const
{
	DataBase& db = SingletonDataBase::Instance();
	int sum = 0;
	for (int i = 0; i < db.size(accType); i++)
	{
		sum += db.accountGet(accType, i)->getBudget(monthIdx);
	}
	return sum;
}

int Budget::cellValue(int rowNumber, int columnId) const
{
	if (columnId == COL_YEAR)
	{
		int sum = 0;
		for (int col = COL_JAN; col <= COL_DEC; col++)
		{
			sum += cellValue(rowNumber, col);
		}
		return sum;
	}

	const int monthIdx = columnId - COL_JAN;
	switch (getRowKind(rowNumber))
	{
	case ROW_REAL_SUM:
		return groupSum(DataBase::RealAccount, monthIdx);
	case ROW_VIRT_SUM:
		return groupSum(DataBase::VirtualAccount, monthIdx);
	case ROW_DIFF:
		return groupSum(DataBase::RealAccount, monthIdx) - groupSum(DataBase::VirtualAccount, monthIdx);
	default:
		return getAccountFromRow(rowNumber)->getBudget(monthIdx);
	}
}

// ==============================================================================
// Overloads TableListBoxModel
int Budget::getNumRows()
{
	DataBase& db = SingletonDataBase::Instance();
	if (table)
	{
		// All accounts plus the two group sums and the difference line
		return db.size(DataBase::RealAccount) + db.size(DataBase::VirtualAccount) + 3;
	}
	else
	{
		return 0;
	}
}

void Budget::paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected)
{
	const RowKind kind = getRowKind(rowNumber);
	const bool isSumRow = (kind == ROW_REAL_SUM || kind == ROW_VIRT_SUM || kind == ROW_DIFF);

	if (rowIsSelected)
	{
		g.fillAll (Colours::lightblue);
	}
	else if (isSumRow)
	{
		g.fillAll (sumRowColour);
	}

	g.setColour (Colours::black);
	if (kind == ROW_REAL_SUM || kind == ROW_VIRT_SUM)
	{
		// Heavy line under each group, separating real from virtual
		g.fillRect (0, height-2, width, 2);
	}
}

void Budget::paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected)
{
	String text="";
	Justification just = Justification::centredLeft;
	const RowKind kind = getRowKind(rowNumber);
	const bool isSumRow = (kind == ROW_REAL_SUM || kind == ROW_VIRT_SUM || kind == ROW_DIFF);

	g.setColour (Colours::black);
	if (isSumRow)
	{
		g.setFont (g.getCurrentFont().boldened());
	}

	if (columnId == COL_ACC)
	{
		switch (kind)
		{
		case ROW_REAL_SUM: text = TRANS("Sum real");        break;
		case ROW_VIRT_SUM: text = TRANS("Sum virtual");     break;
		case ROW_DIFF:     text = TRANS("Real - Virtual");  break;
		default:           text = getAccountFromRow(rowNumber)->nameGet(); break;
		}
	}
	else
	{
		just = Justification::centredRight;
		const int val = cellValue(rowNumber, columnId);
		// Account cells are drawn by their editor; sum lines always show a value
		if (val != 0 || isSumRow)
		{
			text = Valeur(val).asString();
		}
	}
	// Amounts end where the text in the editor cells ends (border + caret space)
	const int rightMargin = (columnId == COL_ACC ? 4 : 8);
	g.drawText(text,2,0,width-rightMargin, height, just, true);
	g.fillRect (width-1,0,1,height);
}

Component *Budget::refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate)
{
	Account *acc = getAccountFromRow(rowNumber);

	if (columnId == COL_ACC || acc == 0)
	{
		// No editor for the name column or for sum lines. Rows are recycled, so
		// this cell may still hold an editor from an account row. JUCE does not
		// delete it for us when we return 0.
		delete existingComponentToUpdate;
		return 0;
	}

	BudgetEditor *budgetEditor = static_cast<BudgetEditor*>(existingComponentToUpdate);
	if (budgetEditor == 0)
	{ // Component not yet created. Let's do that
		budgetEditor = new BudgetEditor(acc, rowNumber, columnId);
		budgetEditor->addListener(this);
	}
	budgetEditor->update(acc, rowNumber, columnId);
	budgetEditor->showVal(cellValue(rowNumber, columnId));
	return budgetEditor;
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
void Budget::textEditorTextChanged (TextEditor &editor)
{
	// Keep the amount right aligned while typing
	static_cast<BudgetEditor&>(editor).alignRight();
}
void Budget::textEditorReturnKeyPressed (TextEditor &editor)
{
	commitEdit(editor);
}
void Budget::textEditorEscapeKeyPressed (TextEditor &editor) {}
void Budget::textEditorFocusLost (TextEditor &editor)
{
	commitEdit(editor);
}

void Budget::commitEdit(TextEditor &editor)
{
	BudgetEditor &budgetEditor = static_cast<BudgetEditor&>(editor);
	Account *acc = budgetEditor.getOwner();
	const int colId = budgetEditor.getColNumber();
	const int rowId = budgetEditor.getRowNumber();
	const int newVal = budgetEditor.getVal();

	if (colId == COL_YEAR)
	{
		// Spread the yearly amount evenly over the months. Whatever doesn't
		// divide by 12 is dropped, and the year cell shows the actual total.
		if (newVal != cellValue(rowId, COL_YEAR))
		{
			const int perMonth = newVal / 12;
			for (int month = 0; month < Account::maxBudgetIdx; month++)
			{
				acc->setBudget(month, perMonth);
			}
			acc->pollute();
		}
	}
	else if (newVal != acc->getBudget(colId - COL_JAN))
	{
		acc->setBudget(colId-COL_JAN, newVal);
		acc->pollute();
	}

	// Show the stored values: reformats this cell, updates the year total or the
	// months, and the sum lines are repainted
	refreshRowEditors(rowId);
	table->repaint();
}

void Budget::refreshRowEditors(int rowNumber)
{
	for (int col = COL_JAN; col <= COL_YEAR; col++)
	{
		BudgetEditor *budgetEditor = dynamic_cast<BudgetEditor*>(table->getCellComponent(col, rowNumber));
		if (budgetEditor != 0)
		{
			budgetEditor->showVal(cellValue(rowNumber, col));
		}
	}
}
