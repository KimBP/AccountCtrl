/*
 * AccountView.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNTVIEW_H_
#define ACCOUNTVIEW_H_

//#include "includes.h"
#include "Account.h"
#include "DataBase.h"

class AccountView : public Component,
					public TableListBoxModel,
					public ButtonListener,
					public DataBase::Listener
{
private:
	enum {
		COL_DATE = 1,
		COL_USER,
		COL_DESC,
		COL_VAL,
		COL_BAL,
		COL_CHECK
	};


	// ===================================================
	// Helper class holding the posts to show
	class PostHolder
	{
		public:
			int balance;
			Post* post;

			PostHolder(Post* post, int prevBalance = 0)
			: post(post), balance(prevBalance+post->getValue())
			{
			}
			int balanceSet(int prevBalance) {
				return balance = prevBalance + post->getValue();
			}
	};
	// ===================================================

	//==================================================================0
	// Helper class
	class PostCheckButton : public ToggleButton
	{
	private:
		//Post* owner_;
		int   rowId_;

	public:
		PostCheckButton(Post* owner, int rowId)
		: ToggleButton(String::empty), /*owner_(owner), */rowId_(rowId)
		{
		}
		~PostCheckButton() {
			deleteAllChildren();
		}
		void setRowNumber(int rowId)
		{
			rowId_ = rowId;
		}
		int getRowNumber()
		{
			return rowId_;
		}
	};
	//==================================================================0


	// ===================================================
	// Helper class used for sorting posts in an account
	class PostComparator
	{
	private:
		int direction_;
		int colId_;
	public:
		PostComparator(int colId, bool forwards)
		: direction_(forwards ? 1 : -1)
		  , colId_(colId)
		  {}
		~PostComparator(){}
		int compareElements(PostHolder* first, PostHolder* second)
		{
			int result = 0;
			switch (colId_)
			{
			case COL_BAL: // Makes no sense - use date
			case COL_DATE:
			{
				if (first->post->getDate() < second->post->getDate())
				{
					result = -1;
				}
				else if (first->post->getDate() > second->post->getDate())
				{
					result = 1;
				}
				break;
			}
			case COL_DESC:
				result = first->post->getDesc().compare(second->post->getDesc());
				break;
			case COL_USER:
				result = first->post->getUser().compare(second->post->getUser());
				break;
			case COL_VAL:
			{
				if (first->post->getValue() < second->post->getValue())
				{
					result = -1;
				}
				else if (first->post->getValue() > second->post->getValue())
				{
					result = 1;
				}
				break;
			}
			case COL_CHECK:
				result = (first->post->isChecked() ? 1 : 0) - (second->post->isChecked() ? 1 : 0);
				break;
			}
			return direction_ * result;
		}
	};
	// ===================================================

private:
	Account *account;

	// Local object
	TableListBox *table;

	OwnedArray<PostHolder> postHolderArr;
	int startVal;
	bool viewChecked_; // Should checked be included in list
	bool viewCheck_;   // Should check status be shown
	bool allowCheck_;  // Should check be modifyable - implicit enables viewCheck_
	//int postCheckButtonCnt_;

public:
	AccountView(Account *account,bool viewChecked=false, bool viewCheck=false, bool allowCheck=false);
	virtual ~AccountView();

	void updateBalance();
	int getIdealWidth() const;   // Width that shows all columns

	// ==============================================================================
	// Overloads TableListBoxModel
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);
	Component *refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* exitingComponentToUpdate);
	void sortOrderChanged(int newSortColumnId, bool isForwards);
	void cellClicked(int row, int colId, const MouseEvent& e);

	// ==============================================================================
	// Overloads ButtonListener
	void buttonClicked (Button* buttonThatWasClicked);

	void paint(Graphics &g);
	void resized();

	// ==============================================================================
	// DataBase::Listener
	void postsChanged();

private:
	void loadPosts();   // (Re)builds postHolderArr and startVal from the account
	bool allChecked() const;
	void checkAll(bool check);

};

#endif /* ACCOUNTVIEW_H_ */
