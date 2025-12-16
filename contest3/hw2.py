def can_partition_into_three(nums):
    total_sum = sum(nums)
    if total_sum % 3 != 0:
        return False

    target = total_sum // 3
    n = len(nums)

    # 初始化三维 DP 数组
    dp = [[[False] * (target + 1) for _ in range(target + 1)] for _ in range(n + 1)]
    dp[0][0][0] = True

    for i in range(1, n + 1):
        num = nums[i - 1]
        for j in range(target + 1):
            for k in range(target + 1):
                if dp[i - 1][j][k]:
                    dp[i][j][k] = True  # 不选择当前数
                    if j + num <= target:
                        dp[i][j + num][k] = True  # 放入第一个子集
                    if k + num <= target:
                        dp[i][j][k + num] = True  # 放入第二个子集

    return dp[n][target][target]

nums = [7, 3, 2, 1, 5, 4, 8]
print(can_partition_into_three(nums))  # True