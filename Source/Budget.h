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
#include "Account.h"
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
		COL_DEC,
		COL_YEAR
	};

	// What kind of line a table row shows
	enum RowKind {
		ROW_REAL,      // a real account
		ROW_REAL_SUM,  // sum of all real accounts
		ROW_VIRT,      // a virtual account
		ROW_VIRT_SUM,  // sum of all virtual accounts
		ROW_DIFF       // real sum minus virtual sum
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
		// Show an amount; zero shows as an empty cell
		void showVal(int val)
		{
			setVal(val, false);
			if (0 == val)
			{
				clear();
			}
			alignRight();
		}
		// JUCE 3 TextEditor can't right-justify, so push the text right with
		// the left indent. Must be called whenever the text or width changes.
		void alignRight()
		{
			const Font font = getFont();
			const int textWidth = roundToInt(font.getStringWidthFloat(getText().trimEnd()) + 0.5f)
			                    + font.getStringWidth("  ");   // same right margin as Valeur::asString()
			const int available = getWidth() - getBorder().getLeftAndRight() - 3; // TextEditor keeps 2px for the caret
			setIndents(jmax(4, available - textWidth), 4);
			TextEditor::resized();  // re-layout with the new indent
			repaint();
		}
		void resized() override { alignRight(); }

		void setRowNumber(int rowId) { rowId_ = rowId; }
		int getRowNumber() const { return rowId_; }
		void setColNumber(int colId) { colId_ = colId; }
		int getColNumber() const { return colId_; }
		Account * getOwner() { return owner_; }
	};
	//==================================================================0

public:
	Budget();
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
	RowKind getRowKind(int rowNumber) const;
	Account *getAccountFromRow(int rowNumber) const;
	int groupSum(DataBase::AccountType accType, int monthIdx) const;
	int cellValue(int rowNumber, int columnId) const;
	void commitEdit(TextEditor &editor);
	void refreshRowEditors(int rowNumber);

private:
	TableListBox *table;

};


#endif /* BUDGET_H_ */
