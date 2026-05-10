#include <iostream>
#include <vector>
#include <unordered_map>
#include <iterator>

using namespace std;
int main() {
    class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int,int> pos;

        for(int i=0;i<(int)nums.size();++i)
        {
            int complement = target - nums[i];
            if(pos.find(complement) != pos.end())
            {
                return {pos[complement], i};
            }
            pos[nums[i]] = i;
        }

        return {};
    }
};
}