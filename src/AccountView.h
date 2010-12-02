/*
 * AccountView.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 */

#ifndef ACCOUNTVIEW_H_
#define ACCOUNTVIEW_H_

#include "includes.h"
#include "Account.h"

class AccountView : public Component,
					public TableListBoxModel,
					public ButtonListener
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
	class PostView
	{
		public:
			double balance;
			Post* post;

			PostView(Post* post, double prevBalance = 0)
			: post(post), balance(prevBalance+post->getValue())
			{
			}
			double balanceSet(double prevBalance) {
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
/*		void setPostBehind(Post* owner)
		{
			owner_ = owner;
		}
		Post *getPostBehind()
		{
			return owner_;
		}
*/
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
		int compareElements(PostView* first, PostView* second)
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
	TableListBox *table;

	OwnedArray<PostView> postViewArr;
	double startVal;
	bool viewChecked_; // Should checked be included in list
	bool viewCheck_;   // Should check status be shown
	bool allowCheck_;  // Should check be modifyable - implicit enables viewCheck_
	//int postCheckButtonCnt_;

public:
	AccountView(Account *account,bool viewChecked=false, bool viewCheck=false, bool allowCheck=false);
	virtual ~AccountView();

	void updateBalance();

	// ==============================================================================
	// Overloads TableListBoxModel
	int getNumRows();
	void paintRowBackground (Graphics& g, int rowNumber, int width, int height, bool rowIsSelected);
	void paintCell (Graphics &g, int rowNumber, int columnId, int width, int height, bool rowIsSelected);
	Component *refreshComponentForCell(int rowNumber, int columnId, bool isRowSelected, Component* exitingComponentToUpdate);
	void sortOrderChanged(int newSortColumnId, bool isForwards);

	// ==============================================================================
	// Overloads ButtonListener
	void buttonClicked (Button* buttonThatWasClicked);

	void paint(Graphics &g);
	void resized();


};

#endif /* ACCOUNTVIEW_H_ */
