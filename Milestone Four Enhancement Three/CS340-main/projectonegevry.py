# -*- coding: utf-8 -*-

#Josiah Gevry
#CS340
#Project One

from pymongo import MongoClient
from bson.objectid import ObjectId



class AnimalShelter(object):
    """ CRUD operations for Animal collection in MongoDB """

    def __init__(self, username, password):
        # Initializing the MongoClient. This helps to 
        # access the MongoDB databases and collections.
        # This is hard-wired to use the aac database, the 
        # animals collection, and the aac user.
        # Definitions of the connection string variables are
        # unique to the individual Apporto environment.
        #
        # You must edit the connection variables below to reflect
        # your own instance of MongoDB!
        #
        # Connection Variables
        #
        USER = username
        PASS = password
        HOST = 'nv-desktop-services.apporto.com'
        PORT = 30001
        DB = 'AAC'
        COL = 'animals'
        #
        # Initialize Connection
        #
        self.client = MongoClient('mongodb://%s:%s@%s:%d' % (USER, PASS, HOST, PORT))
        self.database = self.client['%s' % (DB)]
        self.collection = self.database['%s' % (COL)]

    # Complete this create method to implement the C in CRUD.
    # Code provided in example
    def create(self, data):
        if data is not None:
            self.database.animals.insert_one(data)  # data should be dictionary 
            created = True #changes boolean to true if able to enter data into db
        else:
            raise Exception("Nothing to save, because data parameter is empty")
            created = False #changes boolean to false if not able to enter data into db
        return print(created) #prints booleans value

    # Create method to implement the R in CRUD.
    # Searches DB using a key and value
    def read(self, query):
        if query is not None:
            results = self.database.animals.find(query)  # enters findings into result
        else:
            raise Exception("Nothing to find, because data parameter is empty")
        return list(results)  # changes result to list
    
    # Create method to implement the U in CRUD.
    # Searches DB using a key and value and changes data to given value
    def update(self, query, **kwargs):  # brings in key for searching and data for updating info
        newValue = {"$set": kwargs}  # puts data used to update into dictionary
        if newValue is not None:
            changed = self.database.animals.update_many(query, newValue)  # finds points and updates
            return changed.modified_count #returns a number of how many changes were made
        else:
            raise Exception("Nothing to save, because data parameter is empty")
        return 0  # returns a zero if no changes
    
    # Create method to implement the D in CRUD.
    # Searches DB using a key and value and deletes all entries with matching value
    def delete(self, query): 
        if query is not None:
            deleted = self.database.animals.delete_many(query)  # deletes based off key
            return deleted.deleted_count  # returns how many dictionaries were deleted
        else:
            raise Exception("Nothing to delete, because data parameter is empty")
        return 0  # returns a zero if no changes