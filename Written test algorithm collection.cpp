#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <stack>
#include <string>
#include <functional>
#include <ctime>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

using namespace std;

#pragma region 快速排序
class Sorts {
public:
#pragma region QuickSort
	static void QuickSort_Recursive(vector<int>& nums, int left, int right) {
		if (left < right) {
			int pivotPos = Partition(nums, left, right);
			QuickSort_Recursive(nums, left, pivotPos - 1);
			QuickSort_Recursive(nums, pivotPos + 1, right);
		}
	}

	static void QuickSort_NonRecursive(vector<int>& nums, int left, int right) {
		if (left >= right) return;

		stack<pair<int, int>> tasks;
		tasks.push({ left,right });

		while (!tasks.empty()) {
			pair<int, int> curTask = tasks.top();
			tasks.pop();
			int l = curTask.first;
			int r = curTask.second;

			int pivotPos = Partition(nums, l, r);
			if (l < pivotPos - 1)
				tasks.push({ l,pivotPos - 1 });
			if (pivotPos + 1 < r)
				tasks.push({ pivotPos + 1,r });
		}
	}

	static int Partition(vector<int>& nums, int left, int right) {
		int pivot = nums[left];
		while (left < right) {
			while (left < right && nums[right] >= pivot) {
				right--;
			}
			nums[left] = nums[right];
			while (left < right && nums[left] < pivot) {
				left++;
			}
			nums[right] = nums[left];
		}
		nums[left] = pivot;
		return left;
	}
#pragma endregion
};

/*
int main() {
	vector<int> nums1 = { 4,85,62,23,7897,12,661 };
	cout << "Original nums1: ";
	for (int num : nums1) {
		cout << num << " ";
	}

	vector<int> nums2 = nums1;
	cout << endl;

	Sorts::QuickSort_Recursive(nums1, 0, nums1.size() - 1);
	cout << "After QuickSort_Recursive nums1: ";
	for (int num : nums1) {
		cout << num << " ";
	}

	cout << endl;

	Sorts::QuickSort_NonRecursive(nums2, 0, nums2.size() - 1);
	cout << "After QuickSort_NonRecursive nums1: ";
	for (int num : nums2) {
		cout << num << " ";
	}
}
*/
#pragma endregion

#pragma region 归并排序
class MergeSorts{
public:
    void merge(vector<int>& nums,int left,int mid,int right){
        int leftLen = mid - left + 1;
        int rightLen = right - mid;
        vector<int> leftSub(leftLen);
        vector<int> rightSub(rightLen);

        for (int i = 0; i < leftLen; i++)
        {
            leftSub[i] = nums[left + i];
        }

        for(int j = 0; j < rightLen; ++j){
            rightSub[j] = nums[mid + 1 + j];
        }

        //接下来把 leftLen子数组和rightLen子数组 归并 覆盖到原数组nums的[left,right]区间
        int ptrL = 0,ptrR = 0;
        int k = left;
        while (ptrL < leftLen && ptrR < rightLen)
        {
            if(leftSub[ptrL] <= rightSub[ptrR]){
                nums[k] = leftSub[ptrL];
                ++ptrL;
            }else{
                nums[k] = rightSub[ptrR];
                ++ptrR;
            }
            ++k;
        }

        while(ptrL < leftLen){
            nums[k] = leftSub[ptrL];
            ++k;
            ++ptrL;
        }

        while(ptrR < rightLen){
            nums[k] = rightSub[ptrR];
            ++k;
            ++ptrR;
        }
    }

    void mergeSort_recursive(vector<int>& nums,int left,int right){
        if(left >= right) return;

        int mid = left + (right - left) / 2;
        mergeSort_recursive(nums,left,mid);
        mergeSort_recursive(nums,mid + 1,right);

        //进行归并
        merge(nums,left,mid,right);
    }
};

// int main(){
//     vector<int> nums1 = {1,3,2,521,6,2,56,24,55,67};
//     MergeSorts ms;
//     ms.mergeSort_recursive(nums1,0,nums1.size() - 1);

//     for(int num : nums1){
//         cout << num << " ";
//     }
//     return 0;
// }
#pragma endregion

#pragma region 2025秋招 莉莉丝 笔试 算法第1题
class  RescueThePrincess {
public:
	static int TheBestRoute(vector<vector<int>>& map) {
		int m = map.size();
		int n = map[0].size();
		vector<vector<int>> dp(m, vector<int>(n, 0));  //dp[i][j]表示骑士从[i,j]处走到[m - 1,n - 1]处至少需要的血量
		dp[m - 1][n - 1] = map[m - 1][n - 1] < 0 ? 1 - map[m - 1][n - 1] : 1;
		for (int i = n - 2; i >= 0; --i)
			dp[m - 1][i] = map[m - 1][i] < dp[m - 1][i + 1] ? dp[m - 1][i + 1] - map[m - 1][i] : 1;
			
		for (int i = m - 2; i >= 0; --i) 
			dp[i][n - 1] = map[i][n - 1] < dp[i + 1][n - 1] ? dp[i + 1][n - 1] - map[i][n - 1] : 1;

		for (int i = m - 2; i >= 0; --i) {
			for (int j = n - 2; j >= 0; --j) {  //dp[i][j + 1],dp[i + 1][j]
				dp[i][j] = map[i][j] < min(dp[i][j + 1], dp[i + 1][j]) ? min(dp[i][j + 1], dp[i + 1][j]) - map[i][j] : 1;
			}
		}
		return dp[0][0];
	}
};
/*
int main() {
	vector<vector<int>> map1(3, vector<int>(3, 0));
	map1[0][0] = -2;
	map1[0][1] = -3;
	map1[0][2] = 3;
	map1[1][0] = -5;
	map1[1][1] = -10;
	map1[1][2] = 1;
	map1[2][0] = 0;
	map1[2][1] = 30;
	map1[2][2] = -5;

	int minHealth = RescueThePrincess::TheBestRoute(map1);
	std::cout << minHealth;
}*/
#pragma endregion

#pragma region 2025秋招 莉莉丝 笔试 算法第2题
struct ListNode {
	int val;
	ListNode* next;
	ListNode() {
		val = 0;
		next = nullptr;
	}

	ListNode(int x) : val(x) { next = nullptr; };
	ListNode(int x,ListNode* next) : val(x), next(next) {}
};

class ReorderLinkedList {
public:
	ListNode* reorderedLinkedList(ListNode* head) {
		if (head == nullptr || head->next == nullptr) return head;

		ListNode* cur = head;
		ListNode* newHead = head;
		ListNode* newTrail = head;
		bool isPut2Trail = true;


		while (cur) {
			if (cur == head) {
				ListNode* nextNode = cur->next->next;
				newTrail = newTrail->next;
				newTrail->next = nullptr;
				cur = nextNode;
				isPut2Trail = !isPut2Trail;
				continue;
			}

			ListNode* nextNode = cur->next;
			cur->next = nullptr;

			if (isPut2Trail) {
				newTrail->next = cur;
				newTrail = newTrail->next;
			}
			else {
				cur->next = newHead;
				newHead = cur;
			}
			cur = nextNode;
			isPut2Trail = !isPut2Trail;
		}
		return newHead;
	}
};
/*
int main() {
	//Create a LinkedList
	srand(time(0));

	queue<ListNode*> que;
	for (int i = 0; i < 5; i++) {
		int randomValue = (rand() % 10 + 1);
		ListNode* newNode = new ListNode(randomValue);
		que.push(newNode);
	}

	ListNode* head = que.front();
	ListNode* cur = head;
	que.pop();
	for (int i = 0; i < 4; i++) {
		ListNode* nextNode = que.front();
		que.pop();
		cur->next = nextNode;
		cur = nextNode;
	}

	std::cout << "未排序前的链表： ";
	ListNode* ptr1 = head;
	while (ptr1) {
		std::cout << ptr1->val << " ";
		ptr1 = ptr1->next;
	}

	std::cout << endl;

	std::cout << "排序后的链表： ";
	ReorderLinkedList* rl = new ReorderLinkedList();
	ListNode* newLinkedListHead = rl->reorderedLinkedList(head);
	ListNode* ptr2 = newLinkedListHead;
	while(ptr2){
		std::cout << ptr2->val << " ";
		ptr2 = ptr2->next;
	}
}*/
#pragma endregion

#pragma region 2025秋招 吉比特 笔试 算法第1题
struct DebateCompetition {
	long long getMostVotes(int n, int k, const vector<vector<int>>& skilledness) {
		vector<vector<long long>> dp(n + 1, vector<long long>(2,0));  //dp[i][1]表示第i回合结束，已经使用了技能1的情况下，牛牛所能得到的最大票数差。 (票数差 = 牛牛票数 - 对方票数)
		dp[0][0] = 0;
		dp[0][1] = INT_MIN;
		for (int i = 1; i <= n; ++i) {
			dp[i][0] = dp[i - 1][0] - k + max(skilledness[i - 1][1], skilledness[i - 1][2]);
			dp[i][1] = max(dp[i - 1][0] - k + skilledness[i - 1][0], dp[i - 1][1] - k + max(skilledness[i - 1][1], skilledness[i - 1][2]));
		}
		return max(dp[n][0], dp[n][1]);
	}

	long long getMostVotes2(int n, long long k, const vector<vector<int>>& skilledness) {

		// 使用 long long 类型的DP表
		vector<vector<long long>> dp(n + 1, vector<long long>(2));
		dp[0][0] = 0;
		dp[0][1] = INT32_MIN; // 使用自定义的负无穷
		for (int i = 1; i <= n; ++i) {
			// 将 skilledness 的值转换为 long long 再进行计算，防止运算过程中的溢出
			long long a = skilledness[i - 1][0];
			long long b = skilledness[i - 1][1];
			long long c = skilledness[i - 1][2];
			// 状态转移方程（逻辑与你原来的一致，但变量类型是安全的）
			dp[i][0] = dp[i - 1][0] - k + max(b, c);

			long long path_from_used = dp[i - 1][1] - k + max(b, c);
			long long path_from_not_used = dp[i - 1][0] - k + a;
			dp[i][1] = max(path_from_used, path_from_not_used);
		}
		return max(dp[n][0], dp[n][1]);
	}
};

/*
int main() {
	int n = 0, k = 0;
	for (int i = 0; i < 2; ++i) {
		if (i == 0)
			cin >> n;
		else
			cin >> k;
	}

	vector<vector<int>> skilledness(n, vector<int>(3));
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < 3; ++j)
			cin >> skilledness[i][j];
	}

	DebateCompetition dc;
	long long differenceValue = dc.getMostVotes(n, k, skilledness);

	if (differenceValue >= 0) {
		cout << "yes" << endl;
		cout << differenceValue;
	}
	else {
		cout << "no" << endl;
		cout << -differenceValue;
	}
}*/
#pragma endregion

#pragma region 2025秋招 吉比特 笔试 算法第2题
struct TheLongestInterval {
	pair<int, int> searchForTheLongestInterval(int n,vector<int>& nums) {  //a = {1,0,1,0}
		vector<int> numsPlus(n);  
		for (int i = 0; i < n; ++i)
			numsPlus[i] = 2 * nums[i] - 1;  // b = {1,-1,1,-1}

		unordered_map<int, int> u_map;
		u_map[0] = -1;
		int prefix = 0;
		int maxInterval = 0;
		pair<int, int> resultLR = {};
		for (int i = 0; i < n; ++i) {
			prefix += numsPlus[i];
			if (u_map.count(prefix) == 0) {
				u_map[prefix] = i;			//{prefix = 1,i = 0},{prefix = 0,i = 1}       prefix = {1,0,1,0}
			}
			else {							
				if (i - u_map[prefix] > maxInterval) {		//i = 2,maxInterval = 2 - 0 = 2,resultLR = {1,2}
					maxInterval = i - u_map[prefix]; ;		//i = 3,maxInterval == 2 == 3 - 1,resultLR = {1,2} 
					resultLR = { (u_map[prefix] + 1) + 1, i + 1 };
				}
			}
		}
		return resultLR;  
	}
};

//int main() {
//	int n = 0;
//	cin >> n;
//	vector<int> nums(n);
//	for (int i = 0; i < n; ++i) {
//		cin >> nums[i];
//	}
//
//	TheLongestInterval tli;
//	pair<int, int> result = tli.searchForTheLongestInterval(n, nums);
//	int L = result.first;
//	int R = result.second;
//	cout << L << " " << R << endl;
//}
#pragma endregion

#pragma region 2025秋招 乐元素 笔试 算法第1题
struct HappyElements1 {
	vector<int> rangeAnimals_Space_On(int* animal, int animalLen) {
		int countChicken = 0, countHawk = 0;
		for (int i = 0; i < animalLen; ++i) {
			if (*(animal + i) == 1)  //鸡
				++countChicken;
			else
				++countHawk;
		}

		int majority_animal = (countChicken >= countHawk) ? 1 : 2;
		int minority_animal = (countChicken >= countHawk) ? 2 : 1;
		vector<int> result(animalLen, majority_animal);
		int ptr = 0;
		for (int i = 0; i < min(countChicken,countHawk); ++i) {
			result[ptr] = minority_animal;
			ptr += 2;
		}
		return result;
	}

	vector<int> rangeAnimals_Space_OXX(int* animal, int animalLen) {
		//规定鸡(1)放在偶数位，鹰(2)放在奇数位
		int chicken_pos = 0;
		int hawk_pos = 1;

		while (chicken_pos < animalLen && hawk_pos < animalLen) {
			while (chicken_pos < animalLen && animal[chicken_pos] == 1) {
				chicken_pos += 2;
			}

			while (hawk_pos < animalLen && animal[hawk_pos] == 2) {
				hawk_pos += 2;
			}

			if (chicken_pos < animalLen && hawk_pos < animalLen) {
				swap(animal[chicken_pos], animal[hawk_pos]);
				chicken_pos += 2;
				hawk_pos += 2;
			}
		}
		return vector<int>(animal,animal + animalLen);
	}

	vector<int> Partition(int* animal, int animalLen) {
		int left = 0, right = animalLen - 1;
		while (left < right) {
			while (left < right && animal[left] == 1) {
				++left;
			}

			while (left < right && animal[right] == 2) {
				--right;
			}

			if (left < right) {
				swap(animal[left], animal[right]);
				++left;
				--right;
			}
		}

		return vector<int>(animal, animal + animalLen);
	}
};

//int main() {
//	const int animalLen = 9;
//	int test1[animalLen] = { 1,1,2,1,2,1,2,1,2};
//	HappyElements1 he1;
//	vector<int> result = he1.rangeAnimals_Space_OXX(test1, animalLen);
//	for (int temp : result)
//		cout << temp << " ";
//
//	cout << endl;
//}
#pragma endregion

#pragma region 2025秋招 乐元素 笔试 算法第2题
class HappyElements2 {
public:
	struct Point {
		int x, y;
		Point() {
			x = 0;
			y = 0;
		}
		Point(int X, int Y) : x(X), y(Y) {};
	};

	float distance_square(Point a, Point b) {
		return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
	}

	int GetMaxNumOfAttack(Point releasePosition, float range0, float range1, vector<Point>& monsterPositions) {
		int n = monsterPositions.size();
		if (n == 0) return 0;

		//先用邻接表来表示怪物间形成的图
		vector<vector<int>> adjList(n);  //表中存放的是对应怪物点的下标
		for (int i = 0; i < n; ++i) {
			for (int j = i + 1; j < n; ++j) {
				if (distance_square(monsterPositions[i], monsterPositions[j]) <= range1 * range1) {
					adjList[i].push_back(j);
					adjList[j].push_back(i);
				}
			}
		}

		vector<bool> visited(n, false);
		int maxSubGraphicVertexNums = 0;
		for (int i = 0; i < n; ++i) {
			if (!visited[i]) {  //如果Point monsterPositions[i]没有被访问过，说明找到一个新的连通分量 ,然后以该店进行BFS，来找出此连通分量的所有点
				int currentSubGraphicVertexNums = 0;
				queue<int> que;
				que.push(i);
				++currentSubGraphicVertexNums;
				visited[i] = true;

				bool isSubGraphicReachOut = false;  //该连通分量中是否 至少有一个Point在施法范围之内
				while (!que.empty()) {
					int pointIndex = que.front();
					que.pop();

					if (!isSubGraphicReachOut && distance_square(releasePosition, monsterPositions[pointIndex]) <= range0 * range0) {
						isSubGraphicReachOut = true;
					}

					for (int linkedPoint : adjList[pointIndex]) {
						if (!visited[linkedPoint]) {
							que.push(linkedPoint);
							++currentSubGraphicVertexNums;
							visited[linkedPoint] = true;
						}
					}
				}

				if (isSubGraphicReachOut) {
					maxSubGraphicVertexNums = max(maxSubGraphicVertexNums, currentSubGraphicVertexNums);
				}
			}
		}
		return maxSubGraphicVertexNums;
	}
};
#pragma endregion

#pragma region 2025秋招 乐元素 笔试 算法第3题
struct HappyElements3{
    struct Point
    {
        int x;  //该金矿深度
        int y;  //该金矿黄金数量
        Point(){
            x = 0;
            y = 0;
        }

        Point(int X,int Y) : x(X),y(Y) {} 
    };
	#pragma region 错误解法
	int GetMaxGold_Failed(vector<Point>& mines){
        int col = mines.size();
        int row = 0;
        for(Point& p : mines){
            row = max(row, p.x);   
        }

        vector<vector<int>> map(row,vector<int>(col,0));  //map中每格的数字代表该点的黄金数量，0就代表该点不是金矿
        for (int i = 0; i < col; i++){
            map[mines[i].x - 1][i] = mines[i].y;  //mines[i].x - 1是因为行号从0开始
        }
        
        vector<vector<int>> dp(row,vector<int>(col,0));  //dp[i][j]表示从(0,0)走到(i,j)处所能获得的最大黄金数量
        dp[0][0] = map[0][0];
        for(int j = 1; j < col; ++j){
            dp[0][j] = dp[0][j - 1] + map[0][j];
        }

        for(int i = 1; i < row; ++i){
            dp[i][0] = dp[i - 1][0] + map[i][0];
        }

        for(int i = 1; i < row; ++i){
            for(int j = 1; j < col; ++j){
                dp[i][j] = max(dp[i - 1][j],dp[i][j - 1]) + map[i][j];
            }
        }

        int maxGold = 0;
        for(int i = 0; i < row; ++i){
            for(int j = 0; j < col; ++j){
                maxGold = max(maxGold,dp[i][j]);
            }
        }
        return maxGold;  //时间复杂度O(m*n) m是金矿的最大深度，n是金矿的数量；空间复杂度O(m*n)
    }
	#pragma endregion

	#pragma region 正确解法
	int GetMaxGold(vector<Point>& mines){
		int n = mines.size();
		if(n == 0) return 0;
		if(n == 1) return mines[0].y;

		vector<int> dp(n,0);  //dp[i]表示走到第i个金矿处所能获得的最大黄金数量
		dp[0] = mines[0].y;
		for(int i = 1; i < n; ++i){
			dp[i] = mines[i].y;  //至少能获得该金矿的黄金数量  比如例子：金矿A是 (depth=5, gold=100)，金矿B是 (depth=2, gold=10)，dp[B] 为10而不是0
			for(int j = 0; j < i; ++j){
				if(mines[j].x <= mines[i].x){  //如果第j个金矿在第i个金矿的左上方
					dp[i] = max(dp[i],dp[j] + mines[i].y);
				}
			}
		}

		int maxGold = 0;
		for(int val : dp){
			maxGold = max(maxGold,val);
		}
		return maxGold;  //时间复杂度O(n^2) n是金矿的数量；空间复杂度O(n)
	}
	#pragma endregion
};
#pragma endregion

#pragma region 2025秋招 乐元素 笔试 算法第4题
struct HappyElements4
{
	struct Point
	{
		int x;
		int y;
		Point()
		{
			x = 0;
			y = 0;
		}

		Point(int X, int Y) : x(X), y(Y) {}
	};

	vector<int> MaintainPoints(vector<Point>& points, vector<vector<int>>& behaviors){
		if(behaviors.size() == 0) return vector<int>();

		vector<int> result;
		for(const vector<int>& behavior : behaviors){
			if(behavior.size() == 2){  //插入新点
				points.push_back(Point(behavior[0],behavior[1]));
			}else{  //查询
				int countInRange = 0;  //此次查询操作的结果
				for(Point& p : points){
					if(p.x >= behavior[0] && p.x <= behavior[2] && p.y >= behavior[1] && p.y <= behavior[3]){
						++countInRange;
					}
				}
				result.push_back(countInRange);
			}
		}
		return result;
	}
};

#pragma endregion

#pragma region 2025秋招 库洛 笔试 算法第1题
class Kuro1{
public:
	#pragma region 错误解法
	int getTripleCombinations_Wrong(vector<int>& nums){
		int n = nums.size();
		if(n < 3) return 0;

		QuickSort(nums,0,n - 1);  //先对数组进行排序

		//接下来采用固定长边，双指针寻找两条短边的策略 O(n^2)
		int maxCombinations = 0;
		for(int k = n - 1; k >= 2; --k){
			int left = 0,right = k - 1;
			while(left < right){
				if(nums[left] + nums[right] > nums[k]){  //找到一个能组成三角形的组合
					maxCombinations += (right - left);  //因为数组是有序的，所以对于当前的right，所有[left,right - 1]的点都能和nums[right]、nums[k]组成三角形
					--right;
				}else{
					++left;  //如果当前的left和right不能组成三角形，说明当前边nums[left]太短，那就让left右移，增大短边的长度
				}
			}
		}

		//现在已经找到了所有能组成三角形的组合数，接着进行判断组合内是否存在直角或等边三角形，有则进行剔除
		
		//先剔除存在的直角三角形
		for(int a = 0; a < n - 2; ++a){
			for(int b = a + 1; b < n - 1; ++b){
				int c_square = nums[a] * nums[a] + nums[b] * nums[b];
				int left = b + 1,right = n - 1;
				while(left < right){
					int mid = left + (right - left) / 2;
					int mid_square = nums[mid] * nums[mid];
					if(mid_square == c_square){
						--maxCombinations;  //找到了一个直角三角形组合，进行剔除
						break;
					}else if(mid_square < c_square){
						left = mid + 1;
					}else{
						right = mid - 1;
					}
				}
			}
		}

		//再剔除存在的等边三角形
		for(int i = 0; i < n - 2; ++i){
			if(nums[i] == nums[i + 1] && nums[i] == nums[i + 2]){
				--maxCombinations;  //找到了一个等边三角形组合，进行剔除
			}
		}
		return maxCombinations;  //时间复杂度O(n^2) 空间复杂度O(logn)->快排的递归栈空间
	}
	#pragma endregion

	#pragma region 正确解法
	int getTripleCombinations_On_2(vector<int>& nums){
		int n = nums.size();
		if(n < 3) return 0;

		QuickSort(nums,0,n - 1);  //先对数组进行排序

		//接下来采用固定长边，双指针寻找两条短边的策略 O(n^2)
		long long maxCombinations = 0;
		for(int k = n - 1; k >= 2; --k){
			int left = 0,right = k - 1;
			while(left < right){
				if(nums[left] + nums[right] > nums[k]){  //找到一个能组成三角形的组合
					maxCombinations += (right - left);  //因为数组是有序的，所以对于当前的right，所有[left,right - 1]的点都能和nums[right]、nums[k]组成三角形
					--right;
				}else{
					++left;  //如果当前的left和right不能组成三角形，说明当前边nums[left]太短，那就让left右移，增大短边的长度
				}
			}
		}

		//现在已经找到了所有能组成三角形的组合数，接着进行判断组合内是否存在直角或等边三角形，有则进行剔除
		
		//先剔除存在的直角三角形  也是先固定长边c
		for(int k = n - 1; k >= 2; --k){
			long long c_square = nums[k] * nums[k];
			int left = 0,right = k - 1;
			while(left < right){
				long long sum_square = nums[left] * nums[left] + nums[right] * nums[right];
				if(sum_square == c_square){
					// 如果找到一组，由于可能存在重复元素，需要特殊处理
                	// 例如 {..., 5, 5, ..., 12, 12, 13}
                	// a=5, b=12, c=13. 如果有2个5和2个12，则有2*2=4个直角三角形
					int countLeft = 1, countRight = 1;
					while(left + 1 < right && nums[left] == nums[left + 1]){
						++countLeft;
						++left;
					}

					while(right - 1 > left && nums[right] == nums[right - 1]){
						++countRight;
						--right;
					}

					maxCombinations -= (countLeft * countRight);  //找到了(countLeft * countRight)个直角三角形组合，进行剔除
					++left;
					--right;
				}else if(sum_square < c_square){
					++left;
				}else{
					--right;
				}
			}
		}

		//再剔除存在的等边三角形
		unordered_map<int,int> u_map;  //key是边长，value是该边长出现的次数
		for(int val : nums){
			++u_map[val];
		}
		
		for(const pair<int,int>& p : u_map){
			if(p.second >= 3){
				//如果某个边长出现的次数大于等于3，则说明存在等边三角形组合
				int count = p.second;
				maxCombinations -= (count * (count - 1) * (count - 2)) / 6;  //C(count,3) = count! / (3! * (count - 3)!)
			}
		}
		return (int)maxCombinations;  //时间复杂度O(n^2) 空间复杂度O(n)
	}

	int getTripleCombinations_On_3(vector<int>& nums){
		int n = nums.size();
		if(n < 3) return 0;

		QuickSort(nums,0,n - 1);  //先对数组进行排序
		int maxCombinations = 0;
		for(int k = n - 1; k >= 2; --k){
			int left = 0,right = k - 1;
			while(left < right){
				if(nums[left] + nums[right] > nums[k]){  //找到一个能组成三角形的组合
					for(int i = left; i < right; ++i){
						if(nums[i] * nums[i] + nums[right] * nums[right] == nums[k] *nums[k]){
							continue;
						}

						if(nums[i] == nums[right] && nums[right] == nums[k]){
							continue;
						}

						++maxCombinations;
					}
					--right;
				}else{
					++left;  //如果当前的left和right不能组成三角形，说明当前边nums[left]太短，那就让left右移，增大短边的长度
				}
			}
		}
		return maxCombinations;  //时间复杂度O(n^3) 空间复杂度O(logn)->快排的递归栈空间
	}

	#pragma endregion

	void QuickSort(vector<int>& nums,int left,int right){  
		if(left >= right) return;

		int pivot = nums[left];
		int L = left,R = right;
		while(L < R){
			while(L < R && nums[R] >= pivot) --R;
			nums[L] = nums[R];
			while(L < R && nums[L] < pivot) ++L;
			nums[R] = nums[L];
		}
		nums[L] = pivot;

		QuickSort(nums,left,L - 1);
		QuickSort(nums,L + 1,right);
	}
};
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第1题
struct BokeCity1{
	int str2int(const string& str){
		long long result = 0;
		int i = 0;  //指针

		//先处理前导空格
		while(i < str.length() && std::isspace(str[i])){
			++i;
		}

		//处理正负号
		int sign = 1;  //1表示正数，-1表示负数
		if(i < str.length() && (str[i] == '+' || str[i] == '-')){
			sign = (str[i] == '+') ? 1 : -1;
			++i;
		}

		//处理数字部分
		while(i < str.length() && std::isdigit(str[i])){
			int digit = str[i] - '0';
			
			if((result * 10 + digit) > INT32_MAX){
				return (sign == 1) ? INT32_MAX : INT32_MIN;
			}

			result = result * 10 + digit;
			++i;
		}
		return static_cast<int>(result * sign);
	}
};

// int main(){
// 	string num = "  -0000231*((4";
// 	BokeCity1 bc1;
// 	int result1 = bc1.str2int(num);

// 	//法二：
// 	int result2 = std::stoi(num);
// 	cout << result1 << endl;
// 	cout << result2 << endl;
// 	return 0;
// }
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第2题
struct BokeCity2{
	int countZeroBits(int num){
		unsigned int u_num = static_cast<unsigned int>(num);
		int num_oneBits = countOneBits(u_num);
		int totalNumBits = sizeof(num) * CHAR_BIT;
		return totalNumBits - num_oneBits;
	}

	int countOneBits(unsigned int num){
		int count = 0;
		while(num != 0){  //循环一直执行，直到 u_n 中所有的 1 比特位都被清除
			num &= (num - 1);
			++count;
		}
		return count;
	}
};

// int main(){
// 	unsigned int u_num1 = 121243;
// 	signed int num1 = -4124;

// 	BokeCity2 bc2;
// 	int ans_u_num1 = bc2.countZeroBits(u_num1);
// 	int ans_num1 = bc2.countZeroBits(num1);
// 	cout << ans_u_num1 << "____" << ans_num1 << endl;	 
// }
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第3题
struct BokeCity3{
	bool searchMatrix(vector<vector<int>>& matrix,int target){
		int m = matrix.size(),n = matrix[0].size();
		int startRow = 0,startCol = n - 1;

		while(startRow < m && startCol >= 0){
			if(target < matrix[startRow][startCol]){
				++startRow;
			}else if(target > matrix[startRow][startCol]){
				--startCol;
			}else{
				return true;
			}
		}
		return false;
	}
};

// int main(){
// 	vector<vector<int>> matrix1 = {{1200,200,123,12,6},{600,60,45,4,2},{563,56,35,3,1}};
// 	BokeCity3 bc3;
// 	cout << bc3.searchMatrix(matrix1,123) << "__" << bc3.searchMatrix(matrix1,2222) << endl;
// }
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第4题
struct BokeCity4{
	int FindMinLenArray1(vector<int>& nums,int target){  //前缀和+二分查找
		int minLenRes = nums.size() + 1;
		vector<long long> prefix(nums.size() + 1);  //prefix[i]表示(nums[0],nums[1],...,nums[i-1])连续子数组的和; long long为了防止整数溢出
		prefix[0] = 0;
		
		for(int i = 1; i <= nums.size(); ++i)
			prefix[i] = prefix[i - 1] + nums[i - 1];
		
		//接下来求以下标i开头的，满足和为target的连续子数组的最小结尾下标j (j >= i)
		//若(nums[i],nums[i+1],...,nums[j])满足和 >=target,即prefix[j+1]-prefix[i] >= target 即 prefix[j+1] >= prefix[i] + target
		//因为nums是正整数数组，所以prefix数组单调递增，可以对prefix数组进行二分查找
		for(int i = 0; i < nums.size(); ++i){
			long long targetSum = prefix[i] + (long long)target;
			int left = i + 1,right = prefix.size() - 1;
			while(left <= right){
				int mid = left + (right - left) / 2;
				if(prefix[mid] >= targetSum){  //找到了满足条件的前缀和prefix[j+1]
					minLenRes = min(minLenRes,mid - i);
					right = mid - 1;
				}else{
					left = mid + 1;
				}
			}
		}
		return minLenRes == nums.size() + 1 ? 0 : minLenRes;
	}	

	int FindMinLenArray2(vector<int>& nums,int target){  //暴力解法
		int minLenAns = nums.size() + 1;
		for(int i = 0; i < nums.size(); ++i){
			int left = i,right = i;
			int subSum = 0;
			while(right < nums.size()){
				subSum += nums[right];
				if(subSum >= target){
					minLenAns = min(minLenAns,right - left + 1);
					break;
				}
				++right;
			}
		}
		return minLenAns == nums.size() + 1 ? 0 : minLenAns;
	}

	int FindMinLenArray3(vector<int>& nums,int target){  //滑动窗口
		int minLenAns = nums.size() + 1;
		int start = 0;
		int windowSum = 0;
		
		for(int end = 0; end < nums.size(); ++end){
			windowSum += nums[end];

			while(start <= end && windowSum >= target){
				minLenAns = min(minLenAns,end - start + 1);

				windowSum -= nums[start];
				++start;
			}
		}
		return minLenAns == nums.size() + 1 ? 0 : minLenAns;
	}
};

// int main(){
// 	BokeCity4 bc4;
// 	vector<int> nums1 = {2,3,1,2,4,3};
// 	cout << bc4.FindMinLenArray3(nums1,7) << endl;
// }
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第5题
struct BokeCity5{
	bool isValid(const string& str){
		stack<int> st;  //栈中存的是对应字符的下标
		int i = 0;
		while(i < str.length()){
			if(str[i] == '(' || str[i] == '[' || str[i] == '{'){
				st.push(i);
			}else if(!st.empty() && isMatch(str[st.top()],str[i])){
				st.pop();
			}else{  
				return false;
			}
			++i;
		}
		return st.empty() ? true : false;
	}

	bool isMatch(char left,char right){
		if(left == '(' && right == ')')
			return true;
		if(left == '[' && right == ']')
			return true;
		if(left == '{' && right == '}')
			return true;
		
		return false;
	}
};

// int main(){
// 	BokeCity5 bc5;
// 	string str1 = "({[]})";
// 	string str2 = "({[]]})";
// 	cout << bc5.isValid(str1) << "____" << bc5.isValid(str2) << endl;
// }
#pragma endregion

#pragma region 2025秋招 波克城市 笔试 算法第6题
struct BokeCity6{
	vector<pair<int,int>> deleteConnectedComponents(vector<vector<int>> gems){
		int m = gems.size(),n = gems[0].size();
		vector<vector<bool>> visited(m,vector<bool>(n,false));
		vector<pair<int,int>> gemsToDelete;

		int fourDir[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
		
		for(int i = 0; i < m; ++i){
			for(int j = 0; j < n; ++j){
				if(!visited[i][j] && gems[i][j] != 0){  // 假设宝石颜色值 > 0, 0代表空
					vector<pair<int,int>> componentGems;  //当前组成的连通块
					queue<pair<int,int>> que;
					int startColor = gems[i][j];
					
					que.push({i,j});
					visited[i][j] = true;
					componentGems.push_back({i,j});  //在发现相同颜色的宝石时，就把它加入到本次starColor的连通块中

					while(!que.empty()){  //队列里只存放与startColor相同颜色的宝石
						pair<int,int> newGem = que.front();
						que.pop();

						for(int k = 0; i < 4; ++i){
							int newXX = newGem.first + fourDir[k][0];
							int newYY = newGem.second + fourDir[k][1];
							if(newXX >= 0 && newXX < n && newYY >= 0 && newYY < m && !visited[newXX][newYY] && gems[newXX][newYY] == startColor){
								que.push({newXX,newYY});
								visited[newXX][newYY] = true;
								componentGems.push_back({newXX,newYY});  //在发现相同颜色的宝石时，就把它加入到本次starColor的连通块中
							}
						}
					}
					
					if(componentGems.size() >= 3){
						for(const pair<int,int>& point : componentGems){
							gemsToDelete.push_back(point);
						}
					}
				}
			} 
		}

		for(const pair<int,int>& point : gemsToDelete){
			gems[point.first][point.second] = 0;  //标记为0 以示删除
		}
		return gemsToDelete;
	}
};
#pragma endregion

#pragma region 2025秋招 网易测开 笔试 算法第1题
class DSU{
public:
	DSU(int n): parent(n),size(n,1) {
		for(int i = 0; i < n; ++i){
			parent[i] = i;
		}
	}

	int findDSU(int node){
		int root = node;
		while(root != parent[root]){  //root == parent[root]说明到根了，因为根的父节点就为它自己
			root = parent[root];
		}

		//第一次查找后进行路径压缩，将node节点到根节点路径上所有节点的指针全部直接指向根节点
		while(node != root){
			int curNode = node;
			node = parent[node];  //node的父节点
			parent[curNode] = root;
		}
		return root;
	}

	void unionDSU(int node_i,int node_j){  
		int root_i = findDSU(node_i);
		int root_j = findDSU(node_j);

		if(root_i == root_j) return;

		if(size[root_i] < size[root_j]){
			parent[root_i] = root_j;
			size[root_j] += size[root_i];
		}else{
			parent[root_j] = root_i;
			size[root_i] += size[root_j];
		}
	}

	int typeDumpsNums(unordered_map<string,vector<string>>& dumps){
		if(dumps.size() == 0) return 0;

		int nums_dumps = dumps.size();
		DSU dsu(nums_dumps);
		unordered_map<string,vector<string>> hash_dumps;
		for(const auto& dump : dumps){
			for(const string& hashcode : dump.second){
				hash_dumps[hashcode].push_back(dump.first);
			}
		}
		
		unordered_map<string,int> dump_Index;
		int index = 0;
		for(const auto& dump : dumps){
			dump_Index[dump.first] = index++;
		}

		for(const auto& hashDumpPair : hash_dumps){
			const vector<string>& relatedDumps = hashDumpPair.second;
			int startNode = dump_Index[hashDumpPair.second[0]];
			if(relatedDumps.size() > 1){
				for(const string& dump : relatedDumps){
					int curDumpIndex = dump_Index[dump];
					dsu.unionDSU(startNode,curDumpIndex);
				}
			}
		}

		unordered_set<int> roots;  //存放每个集合的根对应的下标
		for(int i = 0; i < nums_dumps; ++i){
			roots.insert(dsu.findDSU(i));
		}
		return roots.size();
	}

private:
	vector<int> parent;
	vector<int> size;  //size[i]表示以下标i所在的元素为根的集合内的元素个数
};

int main(){
	unordered_map<string,vector<string>> dumps;
	dumps["dump1"] = {"84ad4a1bf2f608","ff2cfd5c9b0120"};
	dumps["dump2"] = {"3fe1452c3e3138","b41cd520fbf980"};
	dumps["dump3"] = {"164a96540b163d","33b3fce066feec"};
	dumps["dump4"] = {"84ad4a1bf2f608","b41cd520fbf980"};

	DSU dsu(dumps.size());
	cout << dsu.typeDumpsNums(dumps) << endl;
	return 0;
}
#pragma endregion

#pragma region A*代码框架
struct Node {
    int x, y;
    int f, g, h;
    Node* parent;
    std::vector<Node*> neiborhoods; 
};

// 1. 为优先队列（小顶堆）定义一个比较器
// 专门用于比较 Node* 指针，基于它们的f值
struct CompareNodePtr {
    bool operator()(const Node* a, const Node* b) const {
        // 返回true代表 a 的优先级“低于” b
        // 为了实现小顶堆（f值小的优先），我们要让f值大的“优先级低”
        return a->f > b->f;
    }
};

class AstarNav {
public:
    // 定义节点状态，用于map
    enum NodeState { NOT_VISITED, IN_OPEN_LIST, IN_CLOSED_LIST };
    vector<Node*> Astar(Node& start, Node& end) {
        // 2. 使用正确的比较器来定义优先队列
        priority_queue<Node*, vector<Node*>, CompareNodePtr> openList;
        // 3. 使用一个map来跟踪所有节点的状态和G值，解决无法查找的问题
        // Key: Node* 指针, Value: 节点状态
        unordered_map<Node*, NodeState> nodeState;
        start.g = 0;
        start.h = /* 计算h值的代码, e.g., heuristic(start, end) */
        start.f = start.g + start.h;
        start.parent = nullptr;
        openList.push(&start);
        nodeState[&start] = IN_OPEN_LIST;
        while (!openList.empty()) {
            Node* n = openList.top();
            openList.pop();
            // 从openList取出后，状态变为IN_CLOSED_LIST
            nodeState[n] = IN_CLOSED_LIST;
            if (n->x == end.x && n->y == end.y) { // 找到了终点
                vector<Node*> path;
                while (n != nullptr) {
                    path.push_back(n);
                    n = n->parent;
                }
                reverse(path.begin(), path.end());
                return path;
            }
            // 遍历邻居
            for (Node* x : n->neiborhoods) {
                // 如果邻居已在closed list中，直接跳过
                if (nodeState.count(x) && nodeState[x] == IN_CLOSED_LIST) {
                    continue;
                }
                int newXG = n->g + cost(*n, *x);
                // --- 这就是你缺失的完整逻辑分支 ---
                // 情况1：邻居x已经在openList中
                if (nodeState.count(x) && nodeState[x] == IN_OPEN_LIST) {
                    if (newXG < x->g) { // 找到了一条更优的路径
                        x->g = newXG;
                        x->f = newXG + x->h; // h值通常不变
                        x->parent = n;
                        // 注意：标准priority_queue不支持更新内部元素。
                        // 这里的简单做法是直接再push一个进去。
                        // pop出来的旧节点如果是过时的，我们通过状态判断来忽略。
                        // 更高效的做法是自己实现支持更新的优先队列。
                        openList.push(x);
                    }
                }
                // 情况2：这是一个全新的节点
                else {
                    x->g = newXG;
                    x->h = /* 计算 x 到 end 的 h值 */
                    x->f = x->g + x->h;
                    x->parent = n;
                    openList.push(x);
                    nodeState[x] = IN_OPEN_LIST;
                }
            }
        }
        return {}; // 没有找到路径
    }
    int cost(Node& n, Node& x) {
        return (n.x != x.x && n.y != x.y) ? 14 : 10;
    }
};
#pragma endregion

#pragma region 2025 沐瞳1 笔试 算法第2题
class MuTong1_2{
public:
	int MinOperations(vector<int>& balls){
		if(balls.size() == 0) return 0; 

		int sum = 0;
		for(int ball : balls){
			sum += ball;
		}

		int avg = 0;
		if(sum % balls.size() != 0)
			return -1;
		else	
			avg = sum / balls.size();

		int moves = 0;  //最终操作数
		int carry = 0;  
		for(int i = 0; i < balls.size() - 1; ++i){
			int diff = balls[i] - avg;
			carry += diff;  //在每一层循环中加上diff后的carry值表示为了让下标0到下标i(包括i)的箱子中数量达到avg,
							//所需要的下标i箱子到下标i+1箱子的转移数
			moves += abs(carry); 
		}

		return moves;
	}
};
#pragma endregion

#pragma region 89trillion 笔试 算法第3题
class the_89trillion1_3{
public:
	int dir[8][2] = {{1,0},{-1,0},{0,1},{0,-1},{1,1},{1,-1},{-1,1},{-1,-1}};

	void bfs(vector<vector<char>>& board,int clickX,int clickY){
    	queue<pair<int,int>> que;
    	que.push({clickX,clickY});

    	while(!que.empty()){
		    pair<int,int> curPoint = que.front();
		    int curX = curPoint.first;
		    int curY = curPoint.second;
		    int mineCount = 0;
		    for(int i = 0; i < sizeof(*dir)/sizeof(dir); ++i){
		        int newX = curX + dir[i][0];
		        int newY = curY + dir[i][1];
		        if(board[newX][newY] = 'M'){
		            ++mineCount;
		        }
		    }
		    if(mineCount == 0){
		        board[curX][curY] = 'B'; 
		    }else{
		        board[curX][curY] = (mineCount);
		    }
		}
	}
};
#pragma endregion

#pragma region 游卡 笔试 算法第1题
class Yokaverse1_1{
public:
	int longestConsecutiveSequence_Option1(vector<int>& nums){  //借助哈希set
		int result = 0;
		unordered_set<int> u_set(nums.begin(),nums.end());
		// for(int num : nums){
		// 	u_set.insert(num);
		// }

		for(int num : u_set){
			//检查nums[i]可不可能是一个连续子序列的起点
			if(u_set.count(num - 1) == 1)
				continue;

			int tempCount = 1;
			int curNum = num;
			while(u_set.count(curNum + 1) == 1){
				++tempCount;
				curNum += 1;
			}
			result = max(result,tempCount);
		}
		return result;
	}

	int longestConsecutiveSequence_Option2(vector<int>& nums){
		if(nums.size() == 0) return 0;

		QuickSort(nums,0,nums.size() - 1);
		int result = 1;
		int curLen = 1;
		for(int i = 1; i < nums.size(); ++i){
			if(nums[i - 1] == nums[i] - 1){
				++curLen;
			}else if(nums[i - 1] == nums[i]){
				continue;
			}else{
				result = max(result,curLen);
				curLen = 1;
			}
			result = max(result,curLen);
		}
		return result;
	}

private:
	void QuickSort(vector<int>& nums,int left,int right){
		int pivotIndex = Partition(nums,left,right);
		if(left < right){
			QuickSort(nums,left,pivotIndex - 1);
			QuickSort(nums,pivotIndex + 1,right);
		}
	}

	int Partition(vector<int>& nums,int l,int r){  //三元取中法 优化随机性
		int mid = (r - l) / 2 + l;
		if (nums[l] > nums[r]) {
            swap(nums[l], nums[r]);
        }
        if (nums[l] > nums[r]) {
            swap(nums[l], nums[r]);
        }
        if (nums[mid] > nums[r]) {
            swap(nums[mid], nums[r]);
        }
		// 经过上面三步，我们已经可以确定:
        // nums[left] 是三者中的最小值
        // nums[mid]  是三者中的中位数 (我们的基准元)
        // nums[right] 是三者中的最大值
        // 2. 将基准元 (nums[mid]) 放置到 right-1 的位置
        // 这样做可以把它“藏”起来，简化分区过程
        swap(nums[mid], nums[r - 1]);
        int pivot = nums[r - 1]; // 确定基准元的值
        // 3. 进行双指针分区
        int i = l;      // 左指针
        int j = r - 1; // 右指针
        // 因为 nums[left] 已经小于等于 pivot, nums[right-1] 就是 pivot
        // 所以循环的指针可以从 left+1 和 right-2 开始，但为清晰起见，我们从 i=left, j=right-1 开始
        while (true) {
            // 左指针向右移动，直到找到一个大于等于 pivot 的元素
            // ++i 确保跳过 left 位置上已经正确的元素
            while (nums[++i] < pivot) {}
            // 右指针向左移动，直到找到一个小于等于 pivot 的元素
            // --j 确保跳过 right-1 位置上的基准元
            while (nums[--j] > pivot) {}
            // 如果两个指针相遇或交错，则分区完成
            if (i >= j) {
                break;
            }
            
            // 交换找到的两个元素
            std::swap(nums[i], nums[j]);
        }
        // 4. 恢复基准元
        // 将基准元（之前藏在 right-1 位置）换到它最终应该在的位置 (i)
        std::swap(nums[i], nums[r - 1]);
        
        // 返回基准元最终的索引
        return i;
	}

	int Partition_Option2(std::vector<int>& nums, int left, int right) {  //随机选择法 优化
        int randIndex = left + rand() % (right - left + 1);
        std::swap(nums[left], nums[randIndex]);
        int pivot = nums[left];
        int j = left;
        for (int i = left + 1; i <= right; ++i) {
            if (nums[i] < pivot) {
                j++;
                std::swap(nums[j], nums[i]);
            }
        }
        std::swap(nums[left], nums[j]);
        return j;
    }
};
#pragma endregion

#pragma region 游卡 笔试 算法第2题
class Yokaverse1_1{
	int longestArithmeticSequence(vector<int>& nums){
		if(nums.size() <= 2) return nums.size();

		sort(nums.begin(),nums.end());
		int maxLen = 0;
		vector<unordered_map<int,int>> dp(nums.size());  //dp[i][d] :以nums[i]结尾，公差为d的子序列的长度
		for(int i = 0; i < nums.size(); ++i){
			for(int j = 0; j < i; ++j){
				int d = nums[i] - nums[j];
				if(dp[j].count(d) == 1){
					dp[i][d] = dp[j][d] + 1;
				}else{
					dp[i][d] = 2;
				}
				maxLen = max(maxLen,dp[i][d]);
			}
		}
		return maxLen;
	}
};
#pragma endregion

#pragma region 星辉 笔试 算法第1题
class Class_power{
public:
	double power(double x,int n){
		if(n == 0) return 1.0;

		if(std::abs(x) < 1e-9){
			if(n > 0) return 0.0;
			else throw std::runtime_error("n < 0,result will become Infinity!");
		}

		if(n == 1) return x;
		
		double result = 1.0;
		long long temp_n = n;
		if(n < 0){
			x = 1.0 / x;
			temp_n = -temp_n;
		}

		while(temp_n > 0){
			if(temp_n % 2 == 1){
				result *= x;
			}

			x *= x;
			temp_n /= 2;
		}
		return result;
	}	
};	 
#pragma endregion

#pragma region 星辉 笔试 算法第2题
class Class_MaxProfit{
public:
	int maxProfit(vector<int>& prices){
		int maxProfit = 0;
		int minPrice = INT32_MAX;
		for(int i = 0; i < prices.size(); ++i){
			int today_price = prices[i];
			minPrice = min(minPrice,today_price);
			int today_profit = today_price - minPrice;
			maxProfit = max(maxProfit,today_profit);
		}
		return maxProfit;
	}
};
#pragma endregion

#pragma region Leetcode 4
class Class_findMedianSortedArrays{
public:
	double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
		double result = 0;

        for(int i : nums2){
			nums1.push_back(i);
		}

		sort(nums1.begin(), nums1.end());
		int len = nums1.size();
		if(len % 2  == 1){
			result = nums1[len / 2];
		}else{
			result = (double)(nums1[len / 2] + nums1[len / 2 - 1]) / 2; 
		}
		return result;
	}
};
#pragma endregion