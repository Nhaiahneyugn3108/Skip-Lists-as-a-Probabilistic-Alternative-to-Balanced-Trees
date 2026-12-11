WEEKLY REPORT 1
SKIP LISTS AS A PROBABILISTIC ALTERNATIVE TO BALANCED TREES
Course: Data Structures and Algorithms (DASA240179E_01FIE)
Project Title: Skip Lists as a Probabilistic Alternative to Balanced Trees
Instructor: Huỳnh Xuân Phụng
Student Name: Nguyễn Hải Anh
Student ID: 25110007
Programming Language: C++
Week: 1 – Understand & Plan
Report Date: December 11, 2026
GitHub Repository: 
Evidence Folder
1. PROBLEM RESTATEMENT
A Skip List is a data structure that uses multiple levels of linked lists to improve searching performance.
Unlike a normal linked list, which searches elements sequentially, a Skip List uses higher levels as shortcuts to skip multiple elements.
A balanced tree such as an AVL tree maintains its balance through rotations. A Skip List uses randomization instead.
The objective of this project is to:
o	Implement a Skip List with insert, search, and delete operations.
o	Configure the maximum level and promotion probability p.
o	Implement an AVL tree for comparison.
o	Compare their search performance.
o	Explain the expected and worst-case complexity.
The main question is whether a Skip List can achieve expected O(log n) performance without explicit rebalancing.
2. CHOSEN APPROACH AND DATA STRUCTURES
2.1. Skip List
A Skip List consists of multiple linked-list levels.
Its main components are:
Component	Description
Node	Stores a key and forward pointers
Head	Starting node
Max Level	Maximum number of levels
Probability (p)	Probability of promotion
Current Level	Highest occupied level
The initial configuration is:
o	Maximum Level: 16
o	Probability p: 0.5
The height of each new node is generated randomly.
The Skip List supports:
o	Insert
o	Search
o	Delete
2.2. AVL Tree
An AVL tree is a self-balancing binary search tree.
It maintains balance by using rotations after insertion and deletion.
The balance factor is:
Balance Factor = Height(Left) - Height(Right)
A valid AVL node must satisfy:
-1 ≤ Balance Factor ≤ 1
The AVL tree supports insert, search, and delete operations.
It will be used as the comparison structure in this project.
3. HAND TRACE
A Skip List with six elements is used to demonstrate the search operation.
Input:
10, 20, 30, 40, 50, 60
The following node heights are assumed:
Key	Height
10	0
20	1
30	0
40	2
50	0
60	1
 
The result is verified manually.


4. TEST PLAN
The following test cases will be used to verify the implementation.
Test	Operation	Expected Result
T1	Search empty list	NOT FOUND
T2	Insert 10, 20, 30	Successful insertion
T3	Search 20	FOUND
T4	Search 99	NOT FOUND
T5	Delete 20	Successful deletion
T6	Search 20 after deletion	NOT FOUND
T7	Insert duplicate 10	Duplicate rejected
T8	Delete from empty list	No error
The implementation will use a unique-key policy.
Performance testing will use datasets containing 100, 10,000, 100,000, and 1,000,000 elements.
At least three different random seeds will be used.


5. SYLLABUS MAPPING
DSA Topic	Application
Linked Lists	Skip List nodes and pointers
Searching	Search operation
Randomization	Random node heights
Complexity Analysis	Expected and worst-case complexity
Trees	AVL Tree implementation
These topics provide the theoretical foundation for the project.


6. INDIVIDUAL SELF-EXPLANATION
6.1. Why was Skip List chosen?
I chose Skip List because it improves searching performance by using multiple linked-list levels. It is an interesting alternative to balanced trees because it does not require explicit rotations.
6.2. Why does Skip List use randomization?
Randomization determines the height of each node .Higher-level nodes create shortcuts that help reduce the number of elements visited during searching.
6.3. Why can Skip List achieve expected O(log n)?
With promotion probability p, the number of nodes decreases at higher levels.
This creates a multi-level structure that allows the search algorithm to skip many elements.
Therefore, its expected search complexity is O(log n).
6.4. How is Skip List different from AVL Tree?
Skip List uses randomization to create levels, while AVL Tree uses rotations to maintain balance. Both structures can achieve O( log n) search performance, but their balancing mechanisms are different.
6.5. What happens if a Skip List has only one level?
It behaves like a normal linked list. Searching may require traversing all elements, resulting in O (n) time complexity.


7. AI USAGE LOG
Ngày	Công cụ AI	Câu lệnh (Prompt)	Tóm tắt kết quả AI	Kiểm chứng và phát hiện	Những điều chỉnh đã thực hiện
10/12/2026	ChatGPT	Giải thích Skip List và so sánh nó với AVL Tree dưới góc độ cấu trúc dữ liệu xác suất và cấu trúc dữ liệu tất định.	Giải thích danh sách liên kết nhiều tầng, chiều cao ngẫu nhiên của các nút, các phép xoay trong AVL Tree và những điểm khác biệt chính giữa chúng.	Đối chiếu các giải thích với yêu cầu của dự án. Nhận thấy rằng tính ngẫu nhiên không đảm bảo hiệu suất logarithmic trong mọi trường hợp thực thi.	Làm rõ sự khác biệt giữa độ phức tạp kỳ vọng O(log n) và độ phức tạp trong trường hợp xấu nhất O(n) của Skip List.
10/12/2026	ChatGPT	Đề xuất các trường hợp kiểm thử chức năng và trường hợp biên cho chương trình Skip List.	Đề xuất các trường hợp kiểm thử cho danh sách rỗng, thêm phần tử, tìm kiếm, xóa, khóa trùng lặp và tập dữ liệu lớn.	So sánh các trường hợp kiểm thử được đề xuất với yêu cầu kiểm thử tối thiểu. Nhận thấy cần xác định rõ cách xử lý các khóa trùng lặp.	Lựa chọn chính sách chỉ chấp nhận các khóa duy nhất, trong đó các thao tác thêm khóa trùng lặp sẽ bị từ chối.
10/12/2026	ChatGPT	Hỗ trợ tổ tôi chức Weekly Report 1 theo yêu cầu của dự án.
Ngắn gọn đơn giản dễ hiểu	Đề xuất cấu trúc báo cáo bao gồm: diễn giải lại vấn đề, thiết kế cấu trúc dữ liệu, mô phỏng thủ công, kế hoạch kiểm thử, liên hệ với nội dung môn học và nhật ký sử dụng AI.	Đối chiếu các phần được đề xuất với yêu cầu bài tập. Nhận thấy một nhật ký AI chung chung chưa thể hiện đầy đủ khả năng đánh giá và phản biện thông tin.	Mở rộng phần AI Usage Log để bao gồm các câu lệnh thực tế, tóm tắt kết quả, quá trình kiểm chứng và những điều chỉnh đã thực hiện.

9.WEEKLY PROGRESS & HOURS SPENT
Total Working Time: 8 Hours
Activity	Time Spent
Problem Analysis & Reading References	3 hours
Data Structure Design & Hand-Tracing	3 hours
Test Plan & Report Writing	2 hours
Total	8 hours
During Week 1, I spent 8 hours understanding the project requirements, studying Skip Lists and AVL Trees, designing the initial data structures, preparing a hand-trace example, and developing the initial test plan.
The main objective was to understand the problem and establish a clear design before starting the implementation in Week 2.

8. PLAN FOR WEEK 2
During Week 2, I will focus on implementing the core data structures.
Planned tasks:
1.	Implement the Skip List node structure.
2.	Implement random-level generation.
3.	Implement insertion, searching, and deletion.
4.	Test the Skip List using the Week 1 test cases.
5.	Begin implementing the AVL Tree.
6.	Verify the correctness of the implemented operations.
7.	Record implementation progress and update the AI Usage Log.
Expected outcome: A working Skip List implementation with basic functional tests.



<img width="451" height="696" alt="image" src="https://github.com/user-attachments/assets/0e62eedf-e791-4a82-9c05-2680d8786876" />
