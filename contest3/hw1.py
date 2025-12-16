def count_sequences(n):
    # 初始化 DP 表，dp[j][m] 表示长度为 j，最大值为 m 的序列数量
    dp = [[0] * (n + 2) for _ in range(n + 1)]
    
    # 初始状态
    dp[1][1] = 1
    
    # 填充 DP 表
    for j in range(2, n + 1):
        for m in range(1, j + 1):
            if m == 1:
                # 如果最大值为 1，只能从前一个最大值为 1 的状态转移
                dp[j][m] = dp[j-1][m]
            else:
                # 状态转移方程
                dp[j][m] = dp[j-1][m] * m + dp[j-1][m-1]
    
    # 计算最终结果
    total = sum(dp[n][m] for m in range(1, n + 1))
    return total

# 示例
n = 2
print(count_sequences(n))  # 输出满足条件的序列数量
