struct sparse_table
{
    // for converting 1 based indexing initialize n=size+1,s[0]=dummy;
    ll mxn, k;
    vector<vector<ll>> table1, table2;
    vector<ll> logs;
    sparse_table(ll n)
    {
        mxn = n;
        logs.resize(n + 1, 0);
        for (int i = 2; i <= mxn; i++) logs[i] = logs[i >> 1] + 1;
        k = logs[mxn] + 1;
        table1.resize(mxn + 1, vector<ll>(k));
        table2.resize(mxn + 1, vector<ll>(k));
    }
    void create_table(vector<ll> &v)
    {
        for (int i = 0; i < mxn; i++) table1[i][0] = table2[i][0] = v[i];
        for (ll i = 1; i < k; i++)
            for (ll j = 0; j + (1 << i) - 1 < mxn; j++)
            {
                table1[j][i] = min(table1[j][i - 1], table1[j + (1 << (i - 1))][i - 1]);
                table2[j][i] = table2[j][i - 1] + table2[j + (1 << (i - 1))][i - 1];
            }
    }
    ll query1(ll x, ll y) // min in [x, y]
    {
        ll lg = logs[y - x + 1];
        return min(table1[x][lg], table1[y - (1 << lg) + 1][lg]);
    }
    ll query2(ll x, ll y) // sum in [x, y]
    {
        ll sum = 0;
        for (ll i = k - 1; i >= 0; i--)
            if ((1LL << i) <= y - x + 1) sum += table2[x][i], x += (1LL << i);
        return sum;
    }
};