<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\EveryMethodOfAClassLosesIt;

interface Orders
{
    #[\NoDiscard]
    public function save(int $id): int;

    #[\NoDiscard]
    public function find(int $id): ?int;
}

?>
-----
<?php

namespace IanFlanagan\RectorRules\RemoveNoDiscardAttributes\Tests\Fixture\EveryMethodOfAClassLosesIt;

interface Orders
{
    public function save(int $id): int;

    public function find(int $id): ?int;
}

?>
