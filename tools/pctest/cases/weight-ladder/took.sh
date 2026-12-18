# usage: took.sh <folder>  -> cell took missed (first squeeze distance cm)
for f in $(find "$1" -name HalfSwordVR.log | sort); do
  c=$(echo $f | grep -o '[a-z0-9]*__[a-z0-9_]*' | head -1 | sed 's/.*__//')
  t=$(grep -c "Two hands: left hand takes" $f); m=$(grep -c "Two hands: left grip squeezed.*\(not on it\|not taken\)" $f)
  d=$(grep -m1 "Two hands: left hand takes" $f | grep -o "([0-9.]* cm from the handle" | grep -o "[0-9.]*")
  echo "$c $t $m $d"
done | awk '{k=$1; n[k]++; if ($2>0) tk[k]++; ms[k]+=$3; if ($4!="") d[k]=d[k] $4 " "} END {for (k in n) printf "%s | took %d/%d | missed squeezes %d | took at cm: %s\n", k, tk[k]+0, n[k], ms[k], d[k]}' | sort
