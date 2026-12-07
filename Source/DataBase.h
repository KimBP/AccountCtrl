/*
 * DataBase.h
 *
 *  Created on: 23/10/2010
 *      Author: kbp
 *
 *  The database is created as a simple singleton
 */

#ifndef DATABASE_H_
#define DATABASE_H_

#include "includes.h"
#include "Account.h"
#include "Post.h"
#include "SingletonHolder.h"

class Account;
class Post;

class DataBase {
	friend class SingletonHolder<DataBase, String>;

public:
	typedef enum {
		RealAccount,
		VirtualAccount
	} AccountType ;

	// One post of an edited transaction, as it should end up
	struct PostEdit
	{
		AccountType accType;
		Post*    post;     // The existing post, or 0 for a new one
		Account* account;  // The account it belongs in
		int      value;    // 0 (or no account) deletes the post
		String   user;
		String   desc;
	};

	// Told when posts were changed or deleted, e.g. by editing a transaction.
	// Called synchronously: anyone holding Post pointers must drop them.
	class Listener
	{
	public:
		virtual ~Listener() {}
		virtual void postsChanged() = 0;
	};

	//static DataBase& Instance(String dataFile = T(""));

private:
	OwnedArray<Account> realAccounts;
	OwnedArray<Account> virtAccounts;
	// Deleted ('closed') accounts. Hidden everywhere, but kept while they hold
	// removed posts that other accounts' transactions still refer to.
	OwnedArray<Account> closedRealAccounts;
	OwnedArray<Account> closedVirtAccounts;
    bool dataChanged{false};
    unsigned int transactionId{1}; // Posts without a TransactionId are loaded with 0, so we start at 1
    String dataFile;
    int prevFindAccount_{-1};
    ListenerList<Listener> listeners;

    // Private constructors etc to avoid external creation and copying
	DataBase();
	virtual ~DataBase();
	DataBase(const DataBase&);
	DataBase& operator=(const DataBase&);

	//Demand from SingletonHolder
	static DataBase* Create(String dataFile = "");
	static void Destroy(DataBase* inst);

public:

	int size(AccountType accType) const;

	bool accountCreate(AccountType accType, String accountName, float startVal=0);
	// Closes the account: all its posts are checked and removed (kept as
	// transaction history), and the account is hidden. It is dropped for good
	// once that history has been purged.
	bool accountDelete(AccountType accType, String accountName);

	bool load(); // Load database from file
	// Version of the data file format, written as its 'Version'
	static const int fileVersionMajor = 0;
	static const int fileVersionMinor = 51;  // 0.51: removed posts kept per account under 'Removed'
	static String fileVersion() { return String(fileVersionMajor*100) + "." + String(fileVersionMinor); }

	bool save(); // Save database to file
	void purgeRemoved();       // Drop removed posts of fully removed transactions (done by save)

	Account* accountGet(AccountType accType, int index) const;
	int accountGroupBalance(AccountType accType) const;

	bool isDataChanged() const;
	void setDataChanged(bool changed);

	unsigned int nextTransactionId() { unsigned int tmp = transactionId++; return tmp; }

	const Post* FindPost(AccountType accType, int transId, const Post* prevPost = 0);

	// The active posts of a transaction in accounts of one type
	void transactionPosts(AccountType accType, unsigned int transId, Array<Post*>& posts) const;
	// A transaction can be edited while all its posts are open:
	// neither checked nor removed. Id 0 (posts from before ids) never is.
	bool isTransactionOpen(unsigned int transId) const;
	// Open, and its real and virtual posts add up to the same amount
	bool isTransactionEditable(unsigned int transId) const;
	// Replaces the posts of an editable transaction with edits: existing posts
	// are updated in place (or deleted), new ones added. Every post of the
	// transaction must be in edits, and real and virtual must balance;
	// otherwise nothing is changed and false is returned. Listeners are told.
	bool applyTransactionEdit(unsigned int transId, const dateObj& date, const Array<PostEdit>& edits);

	void addListener(Listener* listener)    { listeners.add(listener); }
	void removeListener(Listener* listener) { listeners.remove(listener); }

private:
	Account *getByName(OwnedArray<Account> &accArr,String accountName) const;

	// Active accounts of a type followed by its closed ones
	int allAccountsSize(AccountType accType) const;
	Account* allAccountsGet(AccountType accType, int index) const;
};

#define SingletonDataBase SingletonHolder<DataBase, String>

#endif /* DATABASE_H_ */
