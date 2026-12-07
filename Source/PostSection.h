/*
 * PostSection.h
 *
 *  A titled group of NewPostCom rows for one account type (real or virtual)
 *  where rows can be added ("+" or Ctrl++) and removed ("x" or Ctrl+-).
 *  Used when posting a new transaction and when adding posts to an
 *  existing one.
 */

#ifndef POSTSECTION_H_
#define POSTSECTION_H_

#include "includes.h"
#include "NewPostCom.h"

class PostSection; // Forward declaration

// =========================================================
class PostSectionListener
{
public:
	virtual ~PostSectionListener() {}

	// Values to start a new row with
	virtual void newRowDefaults(PostSection* section, int& val, String& user, String& desc) = 0;
	// The total or the number of rows changed
	virtual void sectionChanged(PostSection* section) = 0;
	// The section's ideal height changed
	virtual void sectionResized(PostSection* section) = 0;
};

// =========================================================
class PostSection : public Component,
					public ButtonListener,
					public NewPostComListener,
					private AsyncUpdater
{
public:
	// minRows: rows that are always there (and are kept, emptied, by reset())
	PostSection(DataBase::AccountType accType, const String& title, int minRows);
	virtual ~PostSection();

	void setListener(PostSectionListener* listener);

	int getNumRows() const;
	NewPostCom* getRow(int index) const;
	int getTotal() const;

	void addRow();   // With defaults from the listener; focuses its account
	void reset();    // Back to minRows rows, amounts cleared

	// Posts every row with an amount and an account. Returns how many were posted.
	int doPost(dateObj& date, unsigned int transId);

	// Editing an existing transaction: one row per post
	void loadPosts(const Array<Post*>& posts);
	// Adds an edit per row, and a deleting edit per loaded post whose row
	// was removed
	void collectEdits(Array<DataBase::PostEdit>& edits) const;

	int getIdealHeight() const;

	// ==============================================================
	// Component
	void resized();

	// ==============================================================
	// ButtonListener
	void buttonClicked(Button* buttonThatWasClicked);

	// ==============================================================
	// NewPostComListener
	void valChanged(NewPostCom* newPostCom, int val);
	void valEdited(NewPostCom* newPostCom);
	void addRowRequested(NewPostCom* newPostCom);
	void removeRowRequested(NewPostCom* newPostCom);

private:
	static const int rowHeight = 30;
	static const int rowGap = 5;
	static const int headerHeight = 30;
	static const int boundary = 10;
	static const int smallButtonWidth = 30;
	static const int totalWidth = 160;

	void appendRow(int val, const String& user, const String& desc);
	void updateRemoveButtons();
	void updateTotal();
	void layoutChanged();
	void handleAsyncUpdate(); // Removes the rows in pendingRemoval

	DataBase::AccountType accType;
	int minRows;
	PostSectionListener* listener;

	GroupComponent* group;
	TextButton* addButton;
	Label* totalLabel;
	OwnedArray<NewPostCom> rows;
	OwnedArray<TextButton> removeButtons; // One per row, same index
	Array<NewPostCom*> pendingRemoval;    // Removed asynchronously: the request
	                                      // may come from inside the row itself
	Array<Post*> removedPosts;            // Loaded posts whose rows were removed

	PostSection(const PostSection&);
	PostSection& operator=(const PostSection&);
};

#endif /* POSTSECTION_H_ */
