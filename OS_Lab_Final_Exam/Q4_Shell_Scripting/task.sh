
#!/bin/bash

echo "Enter number of lab sessions (1 to 5):"
read n

for ((i=1; i<=n; i++))
do
    mkdir "lab$i"
    echo "Created lab$i"
done

echo "All lab folders created successfully!"
