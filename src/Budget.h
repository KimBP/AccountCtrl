/*
 * Budget.h
 *
 *  Created on: 05/01/2011
 *      Author: kbp
 */

#ifndef BUDGET_H_
#define BUDGET_H_

#include "includes.h"
#include "Valeur.h"
#include "DataBase.h"

class Budget :	public Component,
				public TableListBoxModel,
				public TextEditorListener
{
private:
	enum {
		COL_ACC = 1,
		COL_JAN,
		COL_FEB,
		COL_MAR,
		COL_APR,
		COL_MAY,
		COL_JUN,
		COL_JUL,
		COL_AUG,
		COL_SEP,
		COL_OCT,
		COL_NOV,
		COL_DEC
	};

	//==================================================================0
	// Helper class
	class BudgetEditor : public ValeurEditor
	{
	private:
		int    rowId_;
		int    colId_;
		Account *owner_;

	public:
		BudgetEditor(Account* owner, int rowId, int colId /*, String val*/)
		: ValeurEditor(String::empty)
			//TextEditor(String::empty)
		, owner_(owner)
		, rowId_(rowId)
		, colId_(colId)
		{
		}
		~BudgetEditor() {
			//deleteAllChildren();
		}
		void update(Account* owner, int rowId, int colId)
		{
			owner_ = owner;
			rowId_ = rowId;
			colId_ = colId;
		}
		void setRowNumber(int rowId) { rowId_ = rowId; }
		int getRowNumber() const { return rowId_; }
		void setColNumber(int colId) { colId_ = colId; }
		int getColNumber() const { return colId_; }
		Account * getOwner() { return owner_; }
	};
	//==================================================================0

public:
	Budget(DataBase* db);
	virtual ~Budget();

	// ==============================================================================
	// Overloads TableListBoxModel
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);
	Component *refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* existingComponentToUpdate);
	void sortOrderChanged(int newSortColumnId, bool isForwards);

	void paint(Graphics &g);
	void resized();

	// ==============================================================================
	// Overloads TextEditorListener
	virtual void textEditorTextChanged (TextEditor &editor);
	virtual void textEditorReturnKeyPressed (TextEditor &editor);
	virtual void textEditorEscapeKeyPressed (TextEditor &editor);
	virtual void textEditorFocusLost (TextEditor &editor);

private:
	Account *getAccountFromRow(int rowNumber);

private:
	DataBase *db;
	TableListBox *table;

};


#endif /* BUDGET_H_ */
