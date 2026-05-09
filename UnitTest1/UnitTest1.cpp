#include "pch.h"
#include "CppUnitTest.h"

#include "../Lab12.9/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace TreeTests
{
    TEST_CLASS(TreeTests)
    {
    public:

        TEST_METHOD(TestCountK)
        {
            Node* root = NULL;

            root = InsertBST(root, 7);
            root = InsertBST(root, 3);
            root = InsertBST(root, 7);
            root = InsertBST(root, 10);
            root = InsertBST(root, 7);

            int result = CountK(root, 7);

            Assert::AreEqual(3, result);

            DeleteSubtree(root);
        }

        
        TEST_METHOD(TestInsertBST)
        {
            Node* root = NULL;

            root = InsertBST(root, 8);
            root = InsertBST(root, 4);
            root = InsertBST(root, 10);

            Assert::AreEqual(8, root->info);
            Assert::AreEqual(4, root->left->info);
            Assert::AreEqual(10, root->right->info);

            DeleteSubtree(root);
        }

        
        TEST_METHOD(TestDeleteNode)
        {
            Node* root = NULL;

            root = InsertBST(root, 8);
            root = InsertBST(root, 4);
            root = InsertBST(root, 10);

            root = DeleteNode(root, 4);

            Assert::IsNull(root->left);

            DeleteSubtree(root);
        }

       
        TEST_METHOD(TestBalanceBST)
        {
            Node* root = NULL;

            root = InsertBST(root, 1);
            root = InsertBST(root, 2);
            root = InsertBST(root, 3);
            root = InsertBST(root, 4);
            root = InsertBST(root, 5);

            root = BalanceBST(root);

            Assert::AreEqual(3, root->info);

            DeleteSubtree(root);
        }
    };
}