<?php

#[NoDiscard]
function twice(int $n): int
{
    return $n * 2;
}

?>
-----
<?php

function twice(int $n): int
{
    return $n * 2;
}

?>
