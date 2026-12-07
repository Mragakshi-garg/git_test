import pandas as pd

# Read the dataset
df = pd.read_csv('/data/training/orders.csv')

# Write your solution below
d=df[df['status']=='Delivered'].copy()
d['high_value_order']=(d['order_amount']>=1000).astype(int)
d['delivery_days']=pd.to_numeric(d['delivery_days'],errors='coerce')

# Store the final DataFrame in result
result=d.groupby('city').agg(
    delivered_orders=('high_value_order','size'),
    total_sales=('order_amount','sum'),
    high_value_orders=('high_value_order','sum'),
    average_delivery_days=('delivery_days','mean')
).reset_index()
result['average_delivery_days']=result['average_delivery_days'].round(1)
result=result.sort_values(['total_sales','city'],ascending=[False,True]).reset_index(drop=True)
result=result[['city','delivered_orders','total_sales','high_value_orders','average_delivery_days']]

# Display the result
print(result)

# Save the final output
result.to_csv('/code/output.csv', index=False)
```[cite: 30, 31, 35]