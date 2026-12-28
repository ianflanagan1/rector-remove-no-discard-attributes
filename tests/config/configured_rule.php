<?php

declare(strict_types=1);

use IanFlanagan\RectorRules\RemoveNoDiscardAttributes\RemoveNoDiscardAttributesRector;
use Rector\Config\RectorConfig;

return RectorConfig::configure()
    ->withRules([RemoveNoDiscardAttributesRector::class]);
